#include <iostream>
#include <string>
#include <vector>
#include <cctype>
#include <stdexcept>
#include <iomanip>

#define ANSI_COLOR_RED     "\x1b[31m"
#define ANSI_COLOR_BLUE    "\x1b[34m"
#define ANSI_COLOR_RESET   "\x1b[0m"

struct CountryInfo {
    std::string name;
    std::string code;
    size_t minLength;
    size_t maxLength;
    size_t areaCodeLength;
};

class PhoneValidator {
private:
    std::vector<CountryInfo> registry;

    void initRegistry() {
        registry = {
            {"USA / Kanada", "1", 11, 11, 3},
            {"Braziliya", "55", 12, 13, 2},
            {"Meksika", "52", 12, 12, 2},
            {"Argentina", "54", 13, 13, 2},
            {"Rossiya / Kazahstan", "7", 11, 11, 3},
            {"Velikobritaniya", "44", 11, 11, 4},
            {"Germaniya", "49", 11, 12, 3},
            {"Francihiya", "33", 11, 11, 1},
            {"Italiya", "39", 11, 12, 3},
            {"Ispaniya", "34", 11, 11, 2},
            {"Polsha", "48", 11, 11, 2},
            {"Belarus", "375", 12, 12, 2},
            {"Ukraina", "380", 12, 12, 2},
            {"Uzbekistan", "998", 12, 12, 2},
            {"Azerbaidjan", "994", 12, 12, 2},
            {"Kitai", "86", 13, 13, 3},
            {"Yaponiya", "81", 12, 12, 2},
            {"Indiya", "91", 12, 12, 2},
            {"Yuzhnaya Koreya", "82", 11, 12, 2}
        };
    }

public:
    PhoneValidator() { initRegistry(); }

    std::string cleanString(const std::string& str) const {
        std::string digits = "";
        for (char ch : str) {
            if (std::isdigit(ch)) digits += ch;
        }
        return digits;
    }

    bool validate(std::string digits, CountryInfo& outMatch, std::string& outArea, std::string& outLocal) const {
        if (digits.length() == 11 && digits[0] == '8') digits[0] = '7';

        CountryInfo bestMatch;
        bool found = false;

        for (const auto& country : registry) {
            if (digits.rfind(country.code, 0) == 0) {
                if (digits.length() >= country.minLength && digits.length() <= country.maxLength) {
                    if (!found || country.code.length() > bestMatch.code.length()) {
                        bestMatch = country;
                        found = true;
                    }
                }
            }
        }

        if (found) {
            outMatch = bestMatch;
            size_t codeLen = bestMatch.code.length();
            size_t areaLen = bestMatch.areaCodeLength;
            outArea = digits.substr(codeLen, areaLen);
            outLocal = digits.substr(codeLen + areaLen);
            return true;
        }
        return false;
    }
};

struct ScalablePhoneNumber {
    std::string rawInput;
    std::string countryName;
    std::string countryCode;
    std::string areaCode;
    std::string localNumber;
    bool isValid;
    std::string errorMessage;

    ScalablePhoneNumber(const std::string& numberStr, const PhoneValidator& validator) {
        rawInput = numberStr;
        std::string digits = validator.cleanString(numberStr);
        CountryInfo match;
        if (validator.validate(digits, match, areaCode, localNumber)) {
            isValid = true;
            countryName = match.name;
            countryCode = match.code;
        }
        else {
            isValid = false;
            errorMessage = "Oshibka: neizvestniy kod ili nevernaya dlina.";
        }
    }

    std::string toPrettyString() const {
        if (!isValid) return "[NEKORREKTNIY NOMER] " + rawInput;
        std::string formattedLocal = "";
        for (size_t i = 0; i < localNumber.length(); ++i) {
            if (i > 0 && (localNumber.length() - i) % 2 == 0 && i != localNumber.length() - 1) {
                if (formattedLocal.back() != '-') formattedLocal += "-";
            }
            formattedLocal += localNumber[i];
        }
        return countryName + ": +" + countryCode + " (" + areaCode + ") " + formattedLocal;
    }
};

void runMassiveUnitTests() {
    PhoneValidator validator;
    std::vector<std::string> testSuite = {
        "+7 (916) 123-45-67", "8 903 777 88 99", "+1 (202) 555-0143",
         "8 928 669 88 34",

        "+49 30 123456",
        "+49 (171) 987-65-43",
        "49309876543",
        "+49 30 1",

        "+86 10 6789 1234", "+55 11 98765-4321",
        "+7 (916) 123",  "+999 12 34 56",
        "ifooIAEJ", "1234567890"
    };

    std::cout << std::left;
    std::cout << "====================================================================================\n";
    std::cout << std::setw(30) << "VHODNAYA STROKA" << " | " << "REZULTAT VALIDACII \n";
    std::cout << "====================================================================================\n";

    for (const auto& testCase : testSuite) {
        ScalablePhoneNumber phone(testCase, validator);
        std::cout << std::setw(30) << testCase << " | ";
        if (phone.isValid) {
            std::cout << ANSI_COLOR_BLUE << "[OK] " << ANSI_COLOR_RESET << phone.toPrettyString() << "\n";
        }
        else {
            std::cout << ANSI_COLOR_RED << "[FAIL] " << ANSI_COLOR_RESET << phone.errorMessage << "\n";
        }
        std::cout << "------------------------------------------------------------------------------------\n";
    }
}

int main() {
    runMassiveUnitTests();
    return 0;
}
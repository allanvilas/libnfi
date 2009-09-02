#ifndef _LIBNFI_STRING_UTILS_H
#define _LIBNFI_STRING_UTILS_H

#include <string>

namespace libnfi {

class StringUtils
{
    public:
        static std::string trim(const std::string &str,
                const char *delims = " \t\n\r");
        static std::string trim_left(const std::string &str,
                const char *delims = " \t\n\r");
        static std::string trim_right(const std::string &str,
                const char *delims = " \t\n\r");

        static void uppercase(std::string &str);
};

inline std::string StringUtils::trim(const std::string &str,
        const char *delims)
{
    return trim_right(trim_left(str, delims), delims);
}

}

#endif

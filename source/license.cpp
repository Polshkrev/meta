#include <license.hpp>

#include <string_view> // std::string_view

#include <fstream> // std::ifstream
#include <sstream> // std::ostringstream

#include <stdexcept> // std::runtime_error

namespace
{
    /**
     * @brief Read a file of a given string path.
     * @param filename Name of the file to read.
     * @returns A static string representation of the contents of the given file.
     * @retval If the file can not be opened, an empty string is returned.
     */
    static std::string __read_file(std::string_view filename)
    {
        const char *name = filename.data();
        std::ifstream input(name);
        if (!input) return {};
        std::ostringstream output;
        output << input.rdbuf();
        return output.str();
    }
}

namespace meta
{
    /**
     * @brief Read the license file.
     * @returns The contents of the license file as a string.
     * @retval If the file can not be opened, an empty string is returned.
     */
    std::string license_t::read(void) const
    {
        return __read_file(path);
    }
}
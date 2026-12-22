#ifndef LICENSE_HPP
#define LICENSE_HPP

#include <string> // std::string

namespace meta
{
    /**
     * @brief Representation of a programme license.
     */
    struct license_t
    {
        enum class type_t
        {
            MIT,
            GNUGPLv3,
            ALv2,
            BSL1,
            BSD2,
            CC0,
            EPL2,
            GAGPLv3,
            GLGPLV2,
            MBSD,
            MPL2,
            UNLICENSE
        };

        /**
         * @brief Type of the license.
         */
        type_t type;

        /**
         * @brief Path where the license file is located.
         */
        std::string path;

        /**
         * @brief Read the license file.
         * @returns The contents of the license file as a string.
         * @retval If the file can not be opened, an empty string is returned.
         */
        std::string read(void) const;
    };
}

#endif // LICENSE_HPP
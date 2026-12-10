#ifndef AUTHOR_HPP_
#define AUTHOR_HPP_

#include <string> // std::string
#include <optional> // std::optional

namespace meta
{
    /**
     * @brief Representation of an author of a programme.
     */
    struct author_t
    {
        /**
         * @brief Name of the author.
         */
        std::string name;

        /**
         * @brief Optional email value of the author.
         */
        std::optional<std::string> email;
    };
}

#endif // AUTHOR_HPP_
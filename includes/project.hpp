#ifndef PROJECT_HPP_
#define PROJECT_HPP_

#include <string> // std::string
#include <optional> // std::optional

#include <author.hpp> // meta::author_t
#include <command.hpp> // meta::command_t
#include <version.hpp> // meta::version_t

namespace meta
{
    /**
     * @brief The meta details of a language-agnostic serializable project.
     */
    struct project_t
    {
        /**
         * @brief Finite list of project types.
         */
        enum class type_t
        {
            Api,
            Bot,
            Documentation,
            Game,
            Library,
            List,
            Application,
        };

        /**
         * @brief Finite list of project statuses.
         */
        enum class status_t
        {
            Development,
            Alpha,
            Beta,
            Stable,
            Maintenance,
            Deprecated,
            Archived
        };

        /**
         * @brief Name of the project.
         */
        std::string name;

        /**
         * @brief Description of the project.
         */
        std::string description;

        /**
         * @brief Author of the project.
         */
        author_t author;

        /**
         * @brief Type of the project.
         */
        type_t type;

        /**
         * @brief Status of the project.
         */
        std::optional<status_t> status;

        /**
         * @brief Optional version information of the project.
         */
        std::optional<version_t> version;
    };
}

#endif // PROJECT_HPP_
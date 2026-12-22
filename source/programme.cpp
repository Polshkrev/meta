#include <programme.hpp>

#include <span> // std::span

#include <sstream> // std::stringstream

#include <command.hpp> // command_t

#define EXCEPTION_IMPLEMENTATION
#define EXCEPTIONS_IMPLEMENTATION
#include "..\build\Kada\lib\cpp\exceptions.hpp" // polutils::ValueError

namespace
{
    /**
     * @brief Mapping of string literals to their respective command types.
     */
    static const std::unordered_map<std::string_view, meta::command_t::type_t> __string_commands =
    {
        {"build", meta::command_t::type_t::BUILD},
        {"run", meta::command_t::type_t::RUN},
        {"test", meta::command_t::type_t::TEST},
        {"serve", meta::command_t::type_t::SERVE},
        {"docs", meta::command_t::type_t::DOCS},
        {"dist", meta::command_t::type_t::DIST},
        {"help", meta::command_t::type_t::HELP},
        {"script", meta::command_t::type_t::SCRIPT},
        {"format", meta::command_t::type_t::FORMAT},
        {"lint", meta::command_t::type_t::LINT},
        {"check", meta::command_t::type_t::CHECK},
        {"clean", meta::command_t::type_t::CLEAN},
        {"install", meta::command_t::type_t::INSTALL}
    };

    /**
     * @brief Mapping of command types to their respective string literals.
     */
    static const std::unordered_map<meta::command_t::type_t, std::string_view> __command_strings =
    {
        {meta::command_t::type_t::BUILD, "build"},
        {meta::command_t::type_t::RUN, "run"},
        {meta::command_t::type_t::TEST, "test"},
        {meta::command_t::type_t::SERVE, "serve"},
        {meta::command_t::type_t::DOCS, "docs"},
        {meta::command_t::type_t::DIST, "dist"},
        {meta::command_t::type_t::HELP, "help"},
        {meta::command_t::type_t::SCRIPT, "script"},
        {meta::command_t::type_t::FORMAT, "format"},
        {meta::command_t::type_t::LINT, "lint"},
        {meta::command_t::type_t::CHECK, "check"},
        {meta::command_t::type_t::CLEAN, "clean"},
        {meta::command_t::type_t::INSTALL, "install"}
    };
}

namespace meta
{
    /**
     * @brief Obtain a command of a programme based on its given type.
     * @param intent Intent to search for the stored command within the programme.
     * @returns A command based on the given intent.
     * @exception If no commands have been defined for the programme, a `ValueError` is throw.
     * @exception If the given intent does not have a string representation, a `KeyError` is thrown.
     * @exception If the given intent can not be reflected, a `KeyError` is thrown.
     * @exception If the given intent has not been defined within the programme, a `KeyError` is thrown.
     */
    command_t programme_t::command(command_t::type_t intent) const
    {
        if (!commands.has_value())
        {
            throw polutils::ValueError("No commands have been defined for the programme: %s.", project.name.c_str());
        }
        const std::unordered_map<std::string, std::vector<std::string>> &value = commands.value();
        if (!__command_strings.contains(intent))
        {
            throw polutils::KeyError("The given intent is not mapped to a string representation.");
        }
        std::string_view intent_view = __command_strings.at(intent);
        if (!__string_commands.contains(intent_view))
        {
            throw polutils::KeyError("The given intent is not defined.");
        }
        const std::string &intent_string = std::string(intent_view);
        if (!value.contains(intent_string))
        {
            std::vector<std::string_view> available = available_commands();
            std::span<std::string_view> available_view{available.data(), available.size()};
            std::string_view available_message = meta::available_commands(available_view);
            throw polutils::KeyError("'%s' is not defined for '%s'\nAvailable Commands: %s.", intent_view.data(), project.name.c_str(), available_message.data());
        }
        std::vector<std::string> values = value.at(intent_string);
        return command_t(intent, values);
    }

    /**
     * @brief Obtain the available commands stored within the programme.
     * @returns A vector of string representations of the commands stored within the programme.
     * @retval If no commands have been defined for the programme, an `empty` vector of strings is returned.
     */
    std::vector<std::string_view> programme_t::available_commands(void) const noexcept
    {
        if (!commands) return std::vector<std::string_view>();
        std::vector<std::string_view> result = std::vector<std::string_view>();
        result.reserve(commands->size());
        std::unordered_map<std::string, std::vector<std::string>>::const_iterator iterator;
        for (iterator = commands->cbegin(); iterator != commands->cend(); ++iterator)
        {
            result.push_back(iterator->first);
        }
        return result;
    }

    /**
     * @brief Read the license of the project.
     * @returns The content of the license.
     * @retval If the license is not defined, `std::nullopt` is returned.
     * @retval If the license can not found, `std::nullopt` is returned.
     */
    std::optional<std::string> programme_t::read_license(void) const
    {
        if (!license) return std::nullopt;
        return std::make_optional(license->read());
    }

    /**
     * @brief Read the version of the project.
     * @returns The string representation of the version.
     * @retval If the version is not defined, `std::nullopt` is returned.
     */
    std::optional<std::string> programme_t::read_version(void) const
    {
        if (!project.version) return std::nullopt;
        return std::make_optional(project.version->to_string());
    }

    /**
     * @brief Flatten a given vector of string commands.
     * @param commands Vector of string representations of the commands passed to the programme.
     * @returns A flattened string representation of the given string commands.
     */
    std::string available_commands(std::span<std::string_view> commands)
    {
        if (commands.empty()) return "[]";
        std::stringstream buffer = std::stringstream();
        buffer << "[";
        for (std::size_t index = 0; index < commands.size(); ++index)
        {
            buffer << commands[index];
            if (index != commands.size() - 1)
            {
                buffer << ", ";
            }
        }
        buffer << "]";
        return buffer.str();
    }

    /**
     * @brief Obtain the intents of command based on the given intents.
     * @param values Non-owning span of intent values passed to the programme.
     * @returns A vector of string representation of each of the given command type intents.
     * @retval If the given span of intent values is empty, an `empty` vector of strings is returned.
     */
    std::vector<std::string_view> intents(std::span<command_t::type_t> values)
    {
        if (values.empty()) return std::vector<std::string_view>();
        std::vector<std::string_view> result = std::vector<std::string_view>();
        result.reserve(values.size());
        for (command_t::type_t value : values)
        {
            result.push_back(__command_strings.at(value));
        }
        return result;
    }

    /**
     * @brief Obtain a vector of command types based on the positional arguments passed into the programme.
     * @param argc Count of the runtime arguments passed to the programme.
     * @param argv Vector of runtime arguments passed to the programme.
     * @returns A vector of command types based on the given runtime argument vector and count.
     * @exception If any of the given arguments have not been added to the string mapping, a `KeyError` is thrown.
     */
    std::vector<command_t::type_t> intent_from_arguments(int argc, const char **argv)
    {
        std::vector<command_t::type_t> result = std::vector<command_t::type_t>();
        result.reserve(argc);
        for (int index = 0; index < argc; ++index)
        {
            const char *argument = argv[index];
            if (!__string_commands.contains(argument)) throw polutils::KeyError("Unknown command: '%s'.", argument);
            result.push_back(__string_commands.at(argument));
        }
        return result;
    }
}
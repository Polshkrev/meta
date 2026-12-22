#ifndef META_HPP
#define META_HPP

#include <cstdint> // std::uint8_t

#include <functional> // std::function

#include <programme.hpp> // programme_t

namespace meta
{
    /**
     * @brief Standardization of a function that can run a given programme with given runtime argument count and arguments.
     */
    using runner_t = std::function<bool(const meta::programme_t &programme, int argc, const char **argv)>;

    /**
     * @brief Standardization of an exit code for a command.
     */
    using exit_code_t = std::uint8_t;

    /**
     * @brief Run a given programme.
     * @param programme Programme to run.
     * @param async Sentinal value to run the programme asynchronously.
     * @param argc Count of the runtime arguments passed into the programme.
     * @param argv Vector of runtime arguments passed to the programme.
     * @returns The exit code of all the commands ran by the programme.
     * @exception If no commands have been defined for the programme, a `ValueError` is thrown.
     * @exception If the given programme's command intent does not have a string representation, a `KeyError` is thrown.
     * @exception If the given programme's command intent can not be reflected, a `KeyError` is thrown.
     * @exception If the given programme's command intent has not been defined within the programme, a `KeyError` is thrown.
     */
    exit_code_t run(const programme_t &programme, bool async, int argc, const char **argv);
}

#endif // META_HPP
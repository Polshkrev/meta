#include <meta.hpp>

namespace
{

    /**
     * @brief Flatten a given span of intents to a given result parameter.
     * @param programme View into a programme with commands to run.
     * @param intents Span of intents to flatten.
     * @param result Out parameter vector to populate with the programme commands' process handles.
     * @exception If no commands have been defined for the programme, a `ValueError` is thrown.
     * @exception If the given programme's intent does not have a string representation, a `KeyError` is thrown.
     * @exception If the given programme's intent can not be reflected, a `KeyError` is thrown.
     * @exception If the given programme's intent has not been defined within the programme, a `KeyError` is thrown.
     */
    void __gather_intents_async(const meta::programme_t &programme, std::span<meta::command_t::type_t> intents, std::vector<process_t> &result)
    {
        for (meta::command_t::type_t intent : intents)
        {
            const meta::command_t &command = programme.command(intent);
            process_t process = command.run_async();
            result.push_back(process);
        }
    }

    /**
     * @brief Flatten a given span of intents.
     * @param programme View into a programme with commands to run.
     * @param intents Span of intents to flatten.
     * @returns True if any of the programme's commands complete successfully, else false.
     * @exception If no commands have been defined for the programme, a `ValueError` is thrown.
     * @exception If the given programme's command intent does not have a string representation, a `KeyError` is thrown.
     * @exception If the given programme's command intent can not be reflected, a `KeyError` is thrown.
     * @exception If the given programme's command intent has not been defined within the programme, a `KeyError` is thrown.
     */
    bool __gather_intents(const meta::programme_t &programme, std::span<meta::command_t::type_t> intents)
    {
        for (meta::command_t::type_t intent : intents)
        {
            const meta::command_t &command = programme.command(intent);
            process_t process = command.run_async();
            bool waited = process_wait(process);
            bool closed = process_close(process);
            if (!waited || !closed) return false;
        }
        return true;
    }

    /**
     * @brief Run the given vector of intents asynchronously.
     * @param programme Programme whose commands run asynchronously.
     * @param intents Runtime intents passed into the programme.
     * @returns A vector of process handles from the ran commands.
     * @exception If no commands have been defined for the programme, a `ValueError` is thrown.
     * @exception If the given programme's command intent does not have a string representation, a `ValueError` is thrown.
     * @exception If the given programme's command intent can not be reflected, a `ValueError` is thrown.
     * @exception If the given programme's command intent has not been defined within the programme, a `ValueError` is thrown.
     */
    std::vector<process_t> __run_intents_async(const meta::programme_t &programme, std::span<meta::command_t::type_t> intents)
    {
        if (intents.empty())
        {
            return { programme.command(meta::command_t::type_t::SCRIPT).run_async() };
        }
        std::vector<process_t> results = std::vector<process_t>();
        results.reserve(intents.size());
        __gather_intents_async(programme, intents, results);
        return results;
    }

    /**
     * @brief Run the given vector of intents.
     * @param programme Programme whose commands run asynchronously.
     * @param intents Runtime intents passed into the programme.
     * @returns True if any of the programme's commands complete successfully, else false.
     * @exception If no commands have been defined for the programme, a `ValueError` is thrown.
     * @exception If the given programme's command intent does not have a string representation, a `KeyError` is thrown.
     * @exception If the given programme's command intent can not be reflected, a `KeyError` is thrown.
     * @exception If the given programme's command intent has not been defined within the programme, a `KeyError` is thrown.
     */
    bool __run_intents(const meta::programme_t &programme, std::span<meta::command_t::type_t> intents)
    {
        if (intents.empty())
        {
            const meta::command_t &command = programme.command(meta::command_t::type_t::SCRIPT);
            process_t process = command.run_async();
            bool waited = process_wait(process);
            bool closed = process_close(process);
            if (!waited || !closed) return false;
        }
        return __gather_intents(programme, intents);
    }

    /**
     * @brief Run the programme's commands asynchronously.
     * @param programme Programme whose commands run asynchronously.
     * @param argc Count of the runtime arguments passed into the programme.
     * @param argv Vector of runtime arguments passed to the programme.
     * @returns True if any of the programme's commands complete successfully, else false.
     * @exception If no commands have been defined for the programme, a `ValueError` is thrown.
     * @exception If the given programme's command intent does not have a string representation, a `KeyError` is thrown.
     * @exception If the given programme's command intent can not be reflected, a `KeyError` is thrown.
     * @exception If the given programme's command intent has not been defined within the programme, a `KeyError` is thrown.
     */
    bool _run_async(const meta::programme_t &programme, int argc, const char **argv)
    {
        std::vector<meta::command_t::type_t> intents = meta::intent_from_arguments(argc, argv);
        std::vector<process_t> results = __run_intents_async(programme, intents);
        for (process_t result : results)
        {
            bool waited = process_wait(result);
            bool closed = process_close(result);
            if (!waited || !closed) return false;
        }
        return true;
    }

    /**
     * @brief Run the programme's commands.
     * @param programme Programme whose commands run synchronously.
     * @param argc Count of the runtime arguments passed into the programme.
     * @param argv Vector of runtime arguments passed to the programme.
     * @returns True if any of the programme's commands complete successfully, else false.
     * @exception If no commands have been defined for the programme, a `ValueError` is thrown.
     * @exception If the given programme's command intent does not have a string representation, a `KeyError` is thrown.
     * @exception If the given programme's command intent can not be reflected, a `KeyError` is thrown.
     * @exception If the given programme's command intent has not been defined within the programme, a `KeyError` is thrown.
     */
    bool _run(const meta::programme_t &programme, int argc, const char **argv)
    {
        std::vector<meta::command_t::type_t> intents = meta::intent_from_arguments(argc, argv);
        return __run_intents(programme, intents);
    }
}

namespace meta
{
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
    exit_code_t run(const meta::programme_t &programme, bool async, int argc, const char **argv)
    {
        meta::runner_t runner = async ? _run_async : _run;
        if (!runner(programme, argc, argv)) return EXIT_FAILURE;
        return EXIT_SUCCESS;
    }
}
#include <meta.hpp> // meta::programme_t, meta::load_file, meta::run 

#define FLAG_IMPLEMENTATION
#include "../build/Kada/lib/c/flag.h" // flag_bool, flag_parse, flag_arguments_count, flag_arguments

#include <rfl/Result.hpp> // rfl::Result
#include <rfl/toml/load.hpp> // rfl::toml::load

/**
 * @brief Handle the runtime flags passed into the programme.
 * @param programme Programme from which the license and version will be accessed.
 * @param license Sentinal flag to display the given programme's license.
 * @param version Sentinal flag to display the given programme's version.
 * @returns True if the function completes successfully, else false.
 */
bool handle_flags(const meta::programme_t &programme, bool license, bool version)
{
    if (!license && !version) return false;
    else if (license)
    {
        const std::string &value = programme.read_license().value_or("");
        std::printf("%s", value.c_str());
        return true;
    }
    else if (version)
    {
        const std::string &value = programme.read_version().value_or("");
        std::printf("%s\n", value.c_str());
        return true;
    }
    return false;
}

int main(int argc, char **argv)
{
    const char *filename = "meta.toml";
    const rfl::Result<meta::programme_t> &programme = rfl::toml::load<meta::programme_t>(filename);
    if (!programme)
    {
        const rfl::Error &error = programme.error();
        std::string_view string = error.what();
        std::fprintf(stderr, "%s\n", string.data());
        return EXIT_FAILURE;
    }
    const bool *async = flag_bool("async", false, "Run the programme as async.");
    const bool *license = flag_bool("l", false, "Read the license file.");
    const bool *version = flag_bool("v", false, "Display the version of the programme.");
    flag_parse(argc, argv);
    if (handle_flags(programme.value(), *license, *version)) return EXIT_SUCCESS;
    return meta::run(programme.value(), *async, flag_arguments_count(), flag_arguments());
}
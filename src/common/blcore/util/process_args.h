#ifndef BLCORE_UTIL_PROCESS_ARGS_H
#define BLCORE_UTIL_PROCESS_ARGS_H

#include "blcore/blcore.h"

#include <string_view>

namespace blcore::util {

class ProcessArgs {
   public:
    explicit ProcessArgs();
    ~ProcessArgs() noexcept(true);

    ProcessArgs(const ProcessArgs&) = delete;
    ProcessArgs(ProcessArgs&&) = delete;
    ProcessArgs& operator=(const ProcessArgs&) = delete;
    ProcessArgs& operator=(ProcessArgs&&) = delete;

    // case insensitive
    [[nodiscard]] bool is_first(std::string_view arg) const;
    [[nodiscard]] bool contains(std::string_view arg) const;

    [[nodiscard]] bool is_make_commandlet() const { return is_first("make"); }
    [[nodiscard]] bool is_editor() const { return contains("-editor"); }
    [[nodiscard]] bool is_game() const { return !is_make_commandlet() && !is_editor(); }

   private:
    wchar_t** m_Argv{nullptr};
    size_t m_Argc{0};
};

}  // namespace blcore::util

#endif  // BLCORE_UTIL_PROCESS_ARGS_H

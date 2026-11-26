#include "blcore/engine/gmalloc.h"

#include "blcore/plugin/globals_api_v1.h"
#include "blcore/plugin/plugin.h"

namespace blcore::engine {

GMalloc gmalloc() {
    const auto gmalloc = globals_api().gmalloc;
    return GMalloc{gmalloc != nullptr ? gmalloc() : nullptr};
}

}  // namespace blcore::engine

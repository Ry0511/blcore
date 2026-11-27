#include "blcore/engine/gmalloc.h"

#include "blcore/ue3/fmalloc.h"

namespace blcore::engine {

GMalloc::GMalloc(ue3::FMalloc** gmalloc) : m_GMalloc{gmalloc} {}

void* GMalloc::malloc(size_t size, uint32_t alignment) const {
    ue3::FMalloc* fmalloc = get();
    return (fmalloc != nullptr)
               ? fmalloc->Malloc(static_cast<uint32_t>(size), alignment)
               : nullptr;
}

void* GMalloc::realloc(void* original, size_t size, uint32_t alignment) const {
    ue3::FMalloc* fmalloc = get();
    return (fmalloc != nullptr)
               ? fmalloc->Realloc(original, static_cast<uint32_t>(size), alignment)
               : nullptr;
}

void GMalloc::free(void* data) const {
    ue3::FMalloc* fmalloc = get();
    if (fmalloc != nullptr && data != nullptr) {
        fmalloc->Free(data);
    }
}

}  // namespace blcore::engine

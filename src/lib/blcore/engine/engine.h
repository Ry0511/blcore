#ifndef BLCORE_ENGINE_ENGINE_H
#define BLCORE_ENGINE_ENGINE_H

#include "blcore/blcore.h"
#include "blcore/engine/gmalloc.h"
#include "blcore/engine/gnames.h"
#include "blcore/engine/gobjects.h"
#include "blcore/engine/object.h"
#include "blcore/plugin/engine_api_v1.h"
#include "blcore/plugin/globals_api_v1.h"
#include "blcore/plugin/plugin.h"
#include "blcore/ue3/mapping/fwd.h"
#include "blcore/ue3/uobject/uclass.h"

namespace blcore::engine {

GObjects gobjects();
GNames gnames();

ue3::UObject* static_find_object(
    ue3::UClass* cls,
    ue3::UObject* outer,
    const wchar_t* name,
    bool exact_class = false
);
void* static_find_object_address();

ue3::UObject* static_load_object(
    ue3::UClass* cls,
    ue3::UObject* outer,
    const wchar_t* name,
    const wchar_t* filename = nullptr,
    uint32_t load_flags = 0,
    ue3::UObject* sandbox = nullptr,
    bool allow_object_reconciliation = true
);
void* static_load_object_address();

ue3::UObject* find_object(const wchar_t* path);

template <typename T = ue3::UObject>
T* find_object(ue3::UClass* cls, const wchar_t* path) {
    return static_cast<T*>(static_find_object(cls, nullptr, path));
}

template <typename T = ue3::UObject>
T* load_object(ue3::UClass* cls, const wchar_t* path, uint32_t load_flags = 0) {
    return static_cast<T*>(static_load_object(cls, nullptr, path, nullptr, load_flags));
}

ue3::UClass* find_class(const wchar_t* path);

}  // namespace blcore::engine

#endif  // BLCORE_ENGINE_ENGINE_H

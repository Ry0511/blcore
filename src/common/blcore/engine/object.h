#ifndef BLCORE_ENGINE_OBJECT_H
#define BLCORE_ENGINE_OBJECT_H

#include "blcore/blcore.h"
#include "blcore/ue3/uobject/uclass.h"
#include "blcore/ue3/uobject/uobject.h"
#include "blcore/ue3/uobject/ustruct.h"

namespace blcore::engine {

inline auto* const ANY_PACKAGE = reinterpret_cast<ue3::UObject*>(~uintptr_t{0});

bool is_instance(const ue3::UObject* obj, const ue3::UClass* cls);
bool is_parent(const ue3::UObject* obj, const ue3::UObject* outer);

}  // namespace blcore::engine

#endif  // BLCORE_ENGINE_OBJECT_H

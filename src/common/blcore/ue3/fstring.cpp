#include "blcore/ue3/fstring.h"

#include "blcore/engine/gmalloc.h"
#include "blcore/util/common.h"

#include <algorithm>
#include <span>
#include <string_view>

namespace blcore::ue3 {

FString::FString(std::wstring_view text) {
    *this = text;
}

FString::FString(std::string_view text) : FString{std::wstring_view{util::widen(text)}} {}

FString::FString(const FString& other) : FString{other.view()} {}

FString& FString::operator=(const FString& other) {
    *this = FString{other};
    return *this;
}

FString::~FString() {
    clear();
}

FString& FString::operator=(std::wstring_view text) {
    if (text.empty()) {
        clear();
        return *this;
    }

    const size_t count = text.size() + 1;
    const size_t bytes = count * sizeof(wchar_t);
    const engine::GMalloc gmalloc = engine::gmalloc();
    Data = static_cast<wchar_t*>((Data != nullptr) ? gmalloc.realloc(Data, bytes) : gmalloc.malloc(bytes));

    const std::span<wchar_t> chars{Data, count};
    std::ranges::copy(text, chars.begin());
    chars.back() = L'\0';

    ArrayNum = static_cast<int32_t>(count);
    ArrayMax = ArrayNum;
    return *this;
}

void FString::clear() {
    engine::gmalloc().free(Data);
    Data = nullptr;
    ArrayNum = 0;
    ArrayMax = 0;
}

}  // namespace blcore::ue3

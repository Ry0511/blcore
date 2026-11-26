#include "blcore/ue3/fstring.h"

#include "blcore/engine/gmalloc.h"
#include "blcore/util/common.h"

#include <algorithm>
#include <span>
#include <string_view>
#include <utility>

namespace blcore::ue3 {

FString::FString(std::wstring_view text) {
    if (text.empty()) {
        return;
    }

    const size_t count = text.size() + 1;
    Data = static_cast<wchar_t*>(engine::gmalloc().malloc(count * sizeof(wchar_t)));

    const std::span chars{Data, count};
    std::ranges::copy(text, chars.begin());
    chars.back() = L'\0';

    ArrayNum = static_cast<int32_t>(count);
    ArrayMax = ArrayNum;
}

FString::FString(std::string_view text) : FString{std::wstring_view{util::widen(text)}} {}

FString::FString(const FString& other) : FString{other.view()} {}

FString::FString(FString&& other) noexcept
    : Data{std::exchange(other.Data, nullptr)},
      ArrayNum{std::exchange(other.ArrayNum, 0)},
      ArrayMax{std::exchange(other.ArrayMax, 0)} {}

FString::~FString() {
    clear();
}

FString& FString::operator=(const FString& other) {
    *this = FString{other};
    return *this;
}

FString& FString::operator=(FString&& other) noexcept {
    clear();
    Data = std::exchange(other.Data, nullptr);
    ArrayNum = std::exchange(other.ArrayNum, 0);
    ArrayMax = std::exchange(other.ArrayMax, 0);
    return *this;
}

FString& FString::operator=(std::wstring_view text) {
    *this = FString{text};
    return *this;
}

void FString::clear() {
    engine::gmalloc().free(Data);
    Data = nullptr;
    ArrayNum = 0;
    ArrayMax = 0;
}

}  // namespace blcore::ue3

#ifndef BLCORE_UE3_FSTRING_H
#define BLCORE_UE3_FSTRING_H

#include "blcore/blcore.h"
#include "blcore/util/common.h"

#include <string>
#include <string_view>
#include <utility>

namespace blcore::ue3 {

#pragma pack(push, 4)

struct FString {
    wchar_t* Data{nullptr};
    int32_t ArrayNum{0};
    int32_t ArrayMax{0};

    FString() = default;
    explicit FString(std::wstring_view text);
    explicit FString(std::string_view text);
    FString(const FString& other);
    FString& operator=(const FString& other);
    ~FString();

    FString(FString&& other) noexcept
        : Data{std::exchange(other.Data, nullptr)},
          ArrayNum{std::exchange(other.ArrayNum, 0)},
          ArrayMax{std::exchange(other.ArrayMax, 0)} {}

    FString& operator=(FString&& other) noexcept {
        clear();
        Data = std::exchange(other.Data, nullptr);
        ArrayNum = std::exchange(other.ArrayNum, 0);
        ArrayMax = std::exchange(other.ArrayMax, 0);
        return *this;
    }

    FString& operator=(std::wstring_view text);

    void clear();

    [[nodiscard]] std::wstring_view view() const {
        return (ArrayNum > 1)
                   ? std::wstring_view{Data, static_cast<size_t>(ArrayNum - 1)}
                   : std::wstring_view{};
    }

    [[nodiscard]] std::string string() const { return util::narrow(view()); }
    [[nodiscard]] const wchar_t* c_str() const { return (ArrayNum > 0) ? Data : L""; }
    [[nodiscard]] size_t size() const { return view().size(); }
    [[nodiscard]] bool empty() const { return view().empty(); }
};

#pragma pack(pop)

}  // namespace blcore::ue3

#endif  // BLCORE_UE3_FSTRING_H

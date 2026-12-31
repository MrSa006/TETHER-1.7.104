#pragma once
#include <REL/Relocation.h>
#include <string_view>
namespace Plugin
{
    using namespace std::literals;
    inline constexpr REL::Version VERSION{ 1, 2, 0, 0 };
    inline constexpr auto NAME = "TETHER"sv;
}

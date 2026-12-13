#pragma once

#include <format>
#include <optional>
#include <string>
#include <variant>

#if __has_include(<spdlog/fmt/fmt.h>)
#	include <spdlog/fmt/fmt.h>
#endif

#include "distribution.hpp"

namespace clib_util::distribution::detail
{
	/// Formats a config entry in the syntax it is read from: 0x12AB~Mod.esp, 0x12AB or Mod.esp.
	template <class FormatContext>
	auto format(const formid_pair& a_pair, FormatContext& a_ctx)
	{
		const auto& [formID, modName] = a_pair;
		if (formID && modName) {
			return std::format_to(a_ctx.out(), "0x{:X}~{}", *formID, *modName);
		} else if (formID) {
			return std::format_to(a_ctx.out(), "0x{:X}", *formID);
		} else if (modName) {
			return std::format_to(a_ctx.out(), "{}", *modName);
		}
		return std::format_to(a_ctx.out(), "NONE");
	}

	/// An EditorID is formatted as is.
	template <class FormatContext>
	auto format(const record& a_record, FormatContext& a_ctx)
	{
		if (const auto pair = std::get_if<formid_pair>(&a_record)) {
			return detail::format(*pair, a_ctx);
		}
		return std::format_to(a_ctx.out(), "{}", std::get<std::string>(a_record));
	}

	struct formatter
	{
		template <class ParseContext>
		constexpr auto parse(ParseContext& a_ctx)
		{
			return a_ctx.begin();
		}

		template <class Value, class FormatContext>
		auto format(const Value& a_value, FormatContext& a_ctx) const
		{
			return detail::format(a_value, a_ctx);
		}
	};
}

template <>
struct std::formatter<clib_util::distribution::formid_pair, char> : clib_util::distribution::detail::formatter
{};

template <>
struct std::formatter<clib_util::distribution::record, char> : clib_util::distribution::detail::formatter
{};

#ifdef FMT_VERSION
template <>
struct fmt::formatter<clib_util::distribution::formid_pair> : clib_util::distribution::detail::formatter
{};

template <>
struct fmt::formatter<clib_util::distribution::record> : clib_util::distribution::detail::formatter
{};
#endif

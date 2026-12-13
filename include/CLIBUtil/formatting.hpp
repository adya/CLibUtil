#pragma once

#include <format>
#include <type_traits>

#include <spdlog/fmt/fmt.h>

#include "editorID.hpp"

namespace clib_util::formatting::detail
{
	/// Formats any form the way xEdit does, omitting EditorID or name when the form has none:
	/// DefaultAshPile2 "Ash Pile" [ACTI:00000022]
	/// defaultBlankTrigger [ACTI:00000F55]
	template <class FormatContext>
	auto format(const RE::TESForm& a_form, FormatContext& a_ctx)
	{
		const std::string_view name = a_form.GetName();
		const auto             edid = editorID::get_editorID(&a_form);
		const auto             type = a_form.GetFormType();
		const auto             formID = a_form.GetFormID();
		if (name.empty() && edid.empty()) {
			return std::format_to(a_ctx.out(), "[{}:{:08X}]", type, formID);
		} else if (name.empty()) {
			return std::format_to(a_ctx.out(), "{} [{}:{:08X}]", edid, type, formID);
		} else if (edid.empty()) {
			return std::format_to(a_ctx.out(), "\"{}\" [{}:{:08X}]", name, type, formID);
		}
		return std::format_to(a_ctx.out(), "{} \"{}\" [{}:{:08X}]", edid, name, type, formID);
	}

	/// Same as for any form, followed by the Base NPC of the actor.
	template <class FormatContext>
	auto format(const RE::Actor& a_actor, FormatContext& a_ctx)
	{
		auto out = format(static_cast<const RE::TESForm&>(a_actor), a_ctx);
		if (const auto npc = a_actor.GetActorBase(); npc) {
			a_ctx.advance_to(out);
			out = std::format_to(a_ctx.out(), " (Base: ");
			a_ctx.advance_to(out);
			out = format(static_cast<const RE::TESForm&>(*npc), a_ctx);
			out = std::format_to(out, ")");
		}
		return out;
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

template <class Form>
	requires std::is_base_of_v<RE::TESForm, Form>
struct std::formatter<Form, char> : clib_util::formatting::detail::formatter
{};

#ifndef SPDLOG_USE_STD_FORMAT
template <class Form>
struct fmt::formatter<Form, char, std::enable_if_t<std::is_base_of_v<RE::TESForm, Form>>> : clib_util::formatting::detail::formatter
{};
#endif

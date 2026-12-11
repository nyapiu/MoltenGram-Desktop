/*
This file is part of Telegram Desktop,
the official desktop application for the Telegram messaging service.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#pragma once

#include "translate_provider.h"

namespace Ui {

// Ported from AltSquad/MoltenGram (Android):
//  - tw/nekomimi/nekogram/translate/source/DeepLTranslator.kt
//  - tw/nekomimi/nekogram/translate/source/YandexTranslator.kt
//  - tw/nekomimi/nekogram/translate/source/LLMTranslator.kt
//    (OpenAI-compatible branch, llm/net/OpenAICompatClient.java)
//
// Keys are read from Exd::Config on every request, never logged and
// never baked into the binary. If no key (or an invalid base URL) is set
// the factory returns nullptr and the caller falls back to the
// built-in provider, exactly like an unavailable platform provider.

enum class MoltenTranslateProviderKind {
	DeepL,
	Yandex,
	OpenAICompatible,
};

[[nodiscard]] std::unique_ptr<TranslateProvider> CreateMoltenTranslateProvider(
	MoltenTranslateProviderKind kind);

// True when the provider has everything it needs (API key, valid URL).
[[nodiscard]] bool MoltenTranslateProviderReady(
	MoltenTranslateProviderKind kind);

// Effective values of the OpenAI-compatible provider for the settings UI.
// NOTE: no secret is ever returned, only the public base URL and model name.
[[nodiscard]] QString MoltenTranslateLlmBaseUrl();
[[nodiscard]] QString MoltenTranslateLlmModel();

} // namespace Ui

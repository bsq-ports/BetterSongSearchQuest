#pragma once

#include "bsml/BSML.hpp"
#include "bsml/BSML/Components/Settings/SliderSetting.hpp"
#include "bsml/BSML/Components/Settings/StringSetting.hpp"
#include "bsml/macros.hpp"
#include "custom-types/coroutine.hpp"
#include "custom-types/macros.hpp"
#include "HMUI/VerticalScrollIndicator.hpp"
#include "System/Action.hpp"
#include "System/Collections/IEnumerator.hpp"
#include "UnityEngine/Coroutine.hpp"
#include "UnityEngine/GameObject.hpp"
#include "UnityEngine/MonoBehaviour.hpp"

namespace BetterSongSearch::UI::Util::BSMLStuff {
    custom_types::Helpers::Coroutine MergeSliders(UnityEngine::GameObject* container, bool constrictValuesMinMax = true);

    void SetStringSettingValue(BSML::StringSetting* element, std::string value);
    void SetSliderSettingValue(BSML::SliderSetting* element, float value);
    void FormatSliderSettingValue(BSML::SliderSetting* element);
    void FormatStringSettingValue(BSML::StringSetting* element);
}  // namespace BetterSongSearch::UI::Util::BSMLStuff

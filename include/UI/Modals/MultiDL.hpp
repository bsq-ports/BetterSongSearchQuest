#pragma once

#include "HMUI/ViewController.hpp"
#include "bsml/macros.hpp"
#include "bsml/BSML.hpp"
#include "HMUI/ModalView.hpp"
#include "bsml/BSML/Components/Settings/SliderSetting.hpp"
#include "bsml/BSML/Components/ModalView.hpp"
#include "bsml/BSML/ViewControllers/HotReloadViewController.hpp"
#include "custom-types/coroutine.hpp"
#include "custom-types/macros.hpp"
#include "UnityEngine/MonoBehaviour.hpp"

DECLARE_CLASS_CODEGEN(BetterSongSearch::UI::Modals, MultiDL, UnityEngine::MonoBehaviour) {
    DECLARE_INSTANCE_METHOD(void, OnEnable);
    DECLARE_CTOR(ctor);

    DECLARE_INSTANCE_METHOD(void, StartMultiDownload);
    DECLARE_INSTANCE_METHOD(void, CloseModal);
    DECLARE_INSTANCE_METHOD(void, OpenModal);

    DECLARE_INSTANCE_FIELD(bool, initialized);
    DECLARE_INSTANCE_FIELD(StringW, existingSongs);
    DECLARE_INSTANCE_FIELD(int, songsToDownload);
    DECLARE_INSTANCE_FIELD(BSML::ModalView*, modal);

    // Sliders that need to be formatted
    DECLARE_INSTANCE_FIELD(BSML::SliderSetting*, multiDlCountSlider);
};

#pragma once

#include "beatsaber-hook/safeptr.hpp"
#include "bsml/BSML.hpp"
#include "bsml/Helpers/creation.hpp"
#include "HMUI/FlowCoordinator.hpp"
#include "HMUI/NoTransitionsButton.hpp"
#include "HMUI/ViewController.hpp"
#include "UI/FlowCoordinators/BetterSongSearchFlowCoordinator.hpp"
#include "UnityEngine/UI/Button.hpp"

namespace BetterSongSearch::UI {
    class Manager {
        HMUI::FlowCoordinator* parentFlow;
        BSML::MenuButton* menuButton;

       public:
        safe_ptr<BetterSongSearch::UI::FlowCoordinators::BetterSongSearchFlowCoordinator*> flow;
        Manager(Manager const&) = delete;  // no accidental copying
        Manager() = default;

        void Init();

        custom_types::Helpers::Coroutine Debug();

        void ShowFlow(bool immediately);

        void Close(bool immediately = false, bool downloadAbortConfim = true);

        void GoToSongSelect();
        void DestroyFlow();
    };

    inline static Manager manager;
}  // namespace BetterSongSearch::UI

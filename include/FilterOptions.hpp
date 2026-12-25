#pragma once

#include <optional>
#include <string>
#include <tuple>
#include <vector>

#include "PluginConfig.hpp"

namespace BetterSongSearch {
    // Keep the on-disk field names and numeric selection IDs stable.
    struct FilterPreset {
        int downloadType = static_cast<int>(FilterTypes::DownloadFilter::All);
        int localScoreType = static_cast<int>(FilterTypes::LocalScoreFilter::All);
        int rankedType = static_cast<int>(FilterTypes::RankedFilter::ShowAll);
        int difficultyFilter = static_cast<int>(FilterTypes::DifficultyFilter::All);
        int charFilter = static_cast<int>(FilterTypes::CharFilter::All);
        int modRequirement = static_cast<int>(FilterTypes::Requirement::Any);

        float minLength = 0;
        float maxLength = 900;
        float minNJS = 0;
        float maxNJS = NJS_FILTER_MAX;
        float minNPS = 0;
        float maxNPS = NPS_FILTER_MAX;

        float minStars = 0;
        float maxStars = STAR_FILTER_MAX;
        int minUploadDate = BEATSAVER_EPOCH;
        int minUploadDateInMonths = 0;
        float minRating = 0;
        int minVotes = 0;

        std::vector<std::string> uploaders;
        bool uploadersBlackList = false;

        bool onlyCuratedMaps = false;
        bool onlyVerifiedMappers = false;
        bool onlyV3Maps = false;

        std::string mapStyleString = "All";
        std::string mapGenreString = "";
        std::string mapGenreExcludeString = "";

        bool operator==(FilterPreset const&) const = default;
    };

    struct FilterProfile : FilterPreset {
        bool IsEqual(FilterProfile const& other) const;

        FilterTypes::DownloadFilter getDownloadType() {
            return (FilterTypes::DownloadFilter) downloadType;
        };
        FilterTypes::LocalScoreFilter getLocalScoreType() {
            return (FilterTypes::LocalScoreFilter) localScoreType;
        };
        FilterTypes::RankedFilter getRankedType() {
            return (FilterTypes::RankedFilter) rankedType;
        };
        FilterTypes::DifficultyFilter getDifficultyFilter() {
            return (FilterTypes::DifficultyFilter) difficultyFilter;
        };
        FilterTypes::CharFilter getCharFilter() {
            return (FilterTypes::CharFilter) charFilter;
        };
        FilterTypes::Requirement getModRequirement() {
            return (FilterTypes::Requirement) modRequirement;
        };
        void setDownloadType(FilterTypes::DownloadFilter value) {
            downloadType = (int) value;
        };
        void setLocalScoreType(FilterTypes::LocalScoreFilter value) {
            localScoreType = (int) value;
        };
        void setRankedType(FilterTypes::RankedFilter value) {
            rankedType = (int) value;
        };
        void setDifficultyFilter(FilterTypes::DifficultyFilter value) {
            difficultyFilter = (int) value;
        };
        void setCharFilter(FilterTypes::CharFilter value) {
            charFilter = (int) value;
        };
        void setModRequirement(FilterTypes::Requirement value) {
            modRequirement = (int) value;
        };

        // This value is valid only if the related filter is not set to "All" and recalculated
        SongDetailsCache::MapCharacteristic charFilterPreprocessed = SongDetailsCache::MapCharacteristic::Custom;
        // This value is valid only if the related filter is not set to "All" and recalculated
        SongDetailsCache::MapDifficulty difficultyFilterPreprocessed = SongDetailsCache::MapDifficulty::Easy;

        uint64_t _mapStyleBitfield = 0;
        uint64_t _mapGenreBitfield = 0;
        uint64_t _mapGenreExcludeBitfield = 0;

        bool isDefaultPreprocessed = true;

        // @brief Checks if the profile is the default profile (no filters)
        bool IsDefault();

        // @brief Recalculates preprocessed values (variables that are used in search)
        void RecalculatePreprocessedValues();

        // @brief Loads the profile from the mod config
        void LoadFromConfig();

        // @brief Resets invalid dropdown selections to their defaults; returns whether anything changed.
        bool ValidateSelections();

        // @brief Saves the profile to the mod config
        void SaveToConfig();

        void PrintToDebug();

        // @brief Counts the included and excluded tags in the profile
        // @return A tuple with the count of included and excluded tags
        std::tuple<int, int> CountTags();

        // @brief Saves the profile to a preset
        // @param presetName The name of the preset to save
        // @return True if the preset was saved successfully
        bool SaveToPreset(std::string presetName) const;

        // @brief Deletes a preset
        // @param presetName The name of the preset to delete
        // @return True if the preset was deleted successfully
        static bool DeletePreset(std::string presetName);

        // @brief Gets a list of all available presets
        // @return A list of all available presets
        static std::vector<std::string> GetPresetList();

        // @brief Loads the profile from a preset
        // @param presetName The name of the preset to load
        // @return The loaded profile
        static std::optional<FilterProfile> LoadFromPreset(std::string presetName);

        void CopyFrom(FilterProfile const& other);
    };
}  // namespace BetterSongSearch

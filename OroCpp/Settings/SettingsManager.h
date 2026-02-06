#pragma once
#include "../Common.h"
#include "AppSettings.h"

namespace OroCpp {

    /// <summary>
    /// Manages application settings persistence using JSON
    /// </summary>
    class SettingsManager {
    public:
        SettingsManager();
        ~SettingsManager();

        /// <summary>
        /// Load settings from JSON file
        /// </summary>
        bool Load();

        /// <summary>
        /// Save settings to JSON file immediately
        /// </summary>
        bool Save();

        /// <summary>
        /// Get the settings object
        /// </summary>
        AppSettings& GetSettings() { return settings_; }
        const AppSettings& GetSettings() const { return settings_; }

        /// <summary>
        /// Update window position
        /// </summary>
        void SetWindowPosition(double left, double top);

        /// <summary>
        /// Update window size
        /// </summary>
        void SetWindowSize(double width, double height);

        /// <summary>
        /// Update keep on top setting
        /// </summary>
        void SetKeepOnTop(bool keepOnTop);

        /// <summary>
        /// Update clock template
        /// </summary>
        void SetClockTemplate(const std::wstring& templateType);

        /// <summary>
        /// Get settings file path
        /// </summary>
        std::wstring GetSettingsFilePath() const { return settingsFilePath_; }

    private:
        AppSettings settings_;
        std::wstring settingsFilePath_;

        void InitializeSettingsPath();
        void CreateDefaultSettings();
        bool ValidateSettings();
    };

} // namespace OroCpp

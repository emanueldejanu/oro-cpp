#include "SettingsManager.h"
#include <fstream>
#include <sstream>

namespace OroCpp {

    SettingsManager::SettingsManager() {
        InitializeSettingsPath();
        CreateDefaultSettings();
    }

    SettingsManager::~SettingsManager() {
    }

    bool SettingsManager::Load() {
        try {
            std::ifstream file(settingsFilePath_);
            if (!file.is_open()) {
                // File doesn't exist, use defaults
                CreateDefaultSettings();
                // Try to save the defaults
                Save();
                return true;
            }

            json j;
            file >> j;
            file.close();

            settings_.FromJson(j);

            if (!ValidateSettings()) {
                CreateDefaultSettings();
                return false;
            }

            return true;
        }
        catch (const std::exception& e) {
            // JSON parse error or file error
            UNREFERENCED_PARAMETER(e);
            CreateDefaultSettings();
            return false;
        }
    }

    bool SettingsManager::Save() {
        try {
            json j = settings_.ToJson();

            std::ofstream file(settingsFilePath_);
            if (!file.is_open()) {
                return false;
            }

            // Write with indentation for readability
            file << j.dump(2);
            file.close();

            return true;
        }
        catch (const std::exception& e) {
            UNREFERENCED_PARAMETER(e);
            return false;
        }
    }

    void SettingsManager::SetWindowPosition(double left, double top) {
        settings_.startUp.windowLeft = left;
        settings_.startUp.windowTop = top;
    }

    void SettingsManager::SetWindowSize(double width, double height) {
        settings_.startUp.windowWidth = width;
        settings_.startUp.windowHeight = height;
    }

    void SettingsManager::SetKeepOnTop(bool keepOnTop) {
        settings_.keepOnTop = keepOnTop;
    }

    void SettingsManager::SetClockTemplate(const std::wstring& templateType) {
        settings_.clockTemplateType = templateType;
    }

    void SettingsManager::InitializeSettingsPath() {
        // Get executable directory
        wchar_t exePath[MAX_PATH];
        GetModuleFileName(NULL, exePath, MAX_PATH);

        // Remove executable name to get directory
        std::wstring dirPath = exePath;
        size_t lastSlash = dirPath.find_last_of(L"\\/");
        if (lastSlash != std::wstring::npos) {
            dirPath = dirPath.substr(0, lastSlash);
        }

        // Settings file in same directory as executable
        settingsFilePath_ = dirPath + L"\\appsettings.json";
    }

    void SettingsManager::CreateDefaultSettings() {
        settings_.keepOnTop = true;
        settings_.SetDefaultWindowPosition();
        settings_.clockTemplateType = L"DefaultTemplate";
    }

    bool SettingsManager::ValidateSettings() {
        // Validate window position and size
        if (settings_.startUp.windowWidth != 0) {
            double width = settings_.startUp.windowWidth;
            if (width < MIN_WINDOW_SIZE || width > 10000) {
                return false;
            }
        }

        if (settings_.startUp.windowHeight != 0) {
            double height = settings_.startUp.windowHeight;
            if (height < MIN_WINDOW_SIZE || height > 10000) {
                return false;
            }
        }

        // Check if window position is on screen
        if (settings_.startUp.windowLeft != 0.0 && settings_.startUp.windowTop != 0.0) {
            double left = settings_.startUp.windowLeft;
            double top = settings_.startUp.windowTop;

            // Simple validation - just check not too far negative
            if (left < -1000 || top < -1000) {
                return false;
            }
        }

        return true;
    }

} // namespace OroCpp

#pragma once
#include "../Common.h"

namespace OroCpp {

    /// <summary>
    /// Startup window position and size
    /// </summary>
    struct StartUpSettings {
        double windowLeft;
        double windowTop;
        double windowWidth;
        double windowHeight;

        // JSON serialization
        NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(
            StartUpSettings,
            windowLeft,
            windowTop,
            windowWidth,
            windowHeight
        )
    };

    /// <summary>
    /// Application settings model
    /// </summary>
    struct AppSettings {
        bool keepOnTop = true;
        StartUpSettings startUp;
        std::wstring clockTemplateType = L"DefaultTemplate";

        // Helper methods
        void SetDefaultWindowPosition() {
            startUp.windowLeft = 100.0;
            startUp.windowTop = 100.0;
            startUp.windowWidth = DEFAULT_WINDOW_WIDTH;
            startUp.windowHeight = DEFAULT_WINDOW_HEIGHT;
        }

        // JSON serialization helper
        json ToJson() const {
            json j;
            j["KeepOnTop"] = keepOnTop;

            json startUpJson;
            if (startUp.windowLeft != 0.0)
                startUpJson["WindowLeft"] = startUp.windowLeft;
            if (startUp.windowTop != 0.0)
                startUpJson["WindowTop"] = startUp.windowTop;
            if (startUp.windowWidth != 0.0)
                startUpJson["WindowWidth"] = startUp.windowWidth;
            if (startUp.windowHeight != 0.0)
                startUpJson["WindowHeight"] = startUp.windowHeight;
            j["StartUp"] = startUpJson;

            // Convert wstring to string for JSON
            std::string templateType(clockTemplateType.begin(), clockTemplateType.end());
            j["ClockTemplateType"] = templateType;

            return j;
        }

        void FromJson(const json& j) {
            if (j.contains("KeepOnTop"))
                keepOnTop = j["KeepOnTop"].get<bool>();

            if (j.contains("StartUp")) {
                const auto& startUpJson = j["StartUp"];
                if (startUpJson.contains("WindowLeft"))
                    startUp.windowLeft = startUpJson["WindowLeft"].get<double>();
                if (startUpJson.contains("WindowTop"))
                    startUp.windowTop = startUpJson["WindowTop"].get<double>();
                if (startUpJson.contains("WindowWidth"))
                    startUp.windowWidth = startUpJson["WindowWidth"].get<double>();
                if (startUpJson.contains("WindowHeight"))
                    startUp.windowHeight = startUpJson["WindowHeight"].get<double>();
            }

            if (j.contains("ClockTemplateType")) {
                std::string templateType = j["ClockTemplateType"].get<std::string>();
                clockTemplateType = std::wstring(templateType.begin(), templateType.end());
            }
        }
    };

} // namespace OroCpp

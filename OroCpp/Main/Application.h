#pragma once
#include "../Common.h"

namespace OroCpp {

    class MainWindow;
    class SettingsManager;

    /// <summary>
    /// Main application class - manages application lifecycle
    /// </summary>
    class Application {
    public:
        Application(HINSTANCE hInstance);
        ~Application();

        // Delete copy constructor and assignment operator
        Application(const Application&) = delete;
        Application& operator=(const Application&) = delete;

        /// <summary>
        /// Initialize the application
        /// </summary>
        bool Initialize();

        /// <summary>
        /// Run the message loop
        /// </summary>
        int Run();

        /// <summary>
        /// Shutdown the application
        /// </summary>
        void Shutdown();

        /// <summary>
        /// Get the application instance
        /// </summary>
        HINSTANCE GetInstance() const { return hInstance_; }

        /// <summary>
        /// Get the main window
        /// </summary>
        MainWindow* GetMainWindow() const { return mainWindow_.get(); }

        /// <summary>
        /// Get the settings manager
        /// </summary>
        SettingsManager* GetSettings() const { return settings_.get(); }

    private:
        HINSTANCE hInstance_;
        ULONG_PTR gdiplusToken_;
        std::unique_ptr<MainWindow> mainWindow_;
        std::unique_ptr<SettingsManager> settings_;

        bool InitializeGdiPlus();
        void ShutdownGdiPlus();
    };

} // namespace OroCpp

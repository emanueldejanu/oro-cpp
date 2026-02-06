#include "Application.h"
#include "../Windows/MainWindow.h"
#include "../Settings/SettingsManager.h"

namespace OroCpp {

    Application::Application(HINSTANCE hInstance)
        : hInstance_(hInstance)
        , gdiplusToken_(0)
    {
    }

    Application::~Application() {
        Shutdown();
    }

    bool Application::Initialize() {
        // Initialize GDI+
        if (!InitializeGdiPlus()) {
            MessageBox(NULL, L"Failed to initialize GDI+", L"Error", MB_ICONERROR);
            return false;
        }

        // Initialize common controls
        INITCOMMONCONTROLSEX icex;
        icex.dwSize = sizeof(INITCOMMONCONTROLSEX);
        icex.dwICC = ICC_WIN95_CLASSES | ICC_TAB_CLASSES;
        InitCommonControlsEx(&icex);

        // Create settings manager
        settings_ = std::make_unique<SettingsManager>();
        if (!settings_->Load()) {
            // Failed to load settings, use defaults
            // This is not a fatal error
        }

        // Create main window
        mainWindow_ = std::make_unique<MainWindow>(hInstance_, settings_.get());
        if (!mainWindow_->Create()) {
            MessageBox(NULL, L"Failed to create main window", L"Error", MB_ICONERROR);
            return false;
        }

        mainWindow_->Show();
        return true;
    }

    int Application::Run() {
        MSG msg = { 0 };

        // Main message loop
        while (GetMessage(&msg, NULL, 0, 0)) {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }

        return static_cast<int>(msg.wParam);
    }

    void Application::Shutdown() {
        // Save settings before exit
        if (settings_ && mainWindow_) {
            // Final save of window position/size
            settings_->Save();
        }

        // Cleanup
        mainWindow_.reset();
        settings_.reset();

        // Shutdown GDI+
        ShutdownGdiPlus();
    }

    bool Application::InitializeGdiPlus() {
        GdiplusStartupInput gdiplusStartupInput;
        Status status = GdiplusStartup(&gdiplusToken_, &gdiplusStartupInput, NULL);
        return (status == Ok);
    }

    void Application::ShutdownGdiPlus() {
        if (gdiplusToken_ != 0) {
            GdiplusShutdown(gdiplusToken_);
            gdiplusToken_ = 0;
        }
    }

} // namespace OroCpp

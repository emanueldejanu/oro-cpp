#pragma once
#include "../Common.h"

namespace OroCpp {

    class SettingsManager;
    class ClockRenderer;
    class CornerButton;
    class CornerThumb;
    class TemplateFactory;
    class PathCache;

    /// <summary>
    /// Main application window - transparent, circular, frameless clock display
    /// </summary>
    class MainWindow {
    public:
        MainWindow(HINSTANCE hInstance, SettingsManager* settings);
        ~MainWindow();

        /// <summary>
        /// Create the window
        /// </summary>
        bool Create();

        /// <summary>
        /// Show the window
        /// </summary>
        void Show();

        /// <summary>
        /// Hide the window
        /// </summary>
        void Hide();

        /// <summary>
        /// Get window handle
        /// </summary>
        HWND GetHandle() const { return hwnd_; }

    private:
        HINSTANCE hInstance_;
        HWND hwnd_;
        SettingsManager* settings_;

        // Rendering
        std::unique_ptr<Bitmap> offscreenBitmap_;
        std::unique_ptr<ClockRenderer> clockRenderer_;
        std::unique_ptr<TemplateFactory> templateFactory_;
        std::unique_ptr<PathCache> pathCache_;

        // Controls
        std::vector<std::unique_ptr<CornerButton>> cornerButtons_;
        std::unique_ptr<CornerThumb> cornerThumb_;

        // State
        int width_;
        int height_;
        bool isDragging_;
        POINT dragOffset_;
        UINT_PTR clockTimer_;
        UINT_PTR settingsSaveTimer_;

        // Resize state
        bool isResizing_;
        POINT resizeStartPos_;
        SIZE resizeStartSize_;

        // Window class registration
        static const wchar_t* WINDOW_CLASS_NAME;
        bool RegisterWindowClass();

        // Window procedure
        static LRESULT CALLBACK StaticWindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
        LRESULT WindowProc(UINT msg, WPARAM wParam, LPARAM lParam);

        // Message handlers
        LRESULT OnCreate();
        LRESULT OnDestroy();
        LRESULT OnTimer(UINT_PTR timerId);
        LRESULT OnMouseMove(int x, int y, WPARAM wParam);
        LRESULT OnMouseLeave();
        LRESULT OnLButtonDown(int x, int y);
        LRESULT OnLButtonUp(int x, int y);
        LRESULT OnCaptureChanged();
        LRESULT OnNcHitTest(int x, int y);
        LRESULT OnSize(int width, int height);
        LRESULT OnMove(int x, int y);

        // Rendering
        void Render();
        void UpdateLayeredWindowFromBitmap();
        void CreateOffscreenBitmap();

        // Settings
        void SaveWindowPosition();
        void SaveWindowSize();
        void ScheduleSettingsSave();

        // Controls
        void CreateControls();
        void UpdateControlPositions();
        CornerButton* HitTestButtons(POINT pt);
    };

} // namespace OroCpp

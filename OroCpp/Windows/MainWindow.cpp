#include "MainWindow.h"
#include "SettingsDialog.h"
#include "../Settings/SettingsManager.h"
#include "../Rendering/ClockRenderer.h"
#include "../Rendering/TemplateFactory.h"
#include "../Controls/CornerButton.h"
#include "../Controls/CornerThumb.h"
#include "../Utils/GdiUtils.h"

namespace OroCpp {

    const wchar_t* MainWindow::WINDOW_CLASS_NAME = L"OroClockWindow";

    MainWindow::MainWindow(HINSTANCE hInstance, SettingsManager* settings)
        : hInstance_(hInstance)
        , hwnd_(NULL)
        , settings_(settings)
        , width_(DEFAULT_WINDOW_WIDTH)
        , height_(DEFAULT_WINDOW_HEIGHT)
        , isDragging_(false)
        , dragOffset_{ 0, 0 }
        , clockTimer_(0)
        , settingsSaveTimer_(0)
        , isResizing_(false)
        , resizeStartPos_{ 0, 0 }
        , resizeStartSize_{ 0, 0 }
    {
    }

    MainWindow::~MainWindow() {
        if (clockTimer_) {
            KillTimer(hwnd_, clockTimer_);
        }
        if (settingsSaveTimer_) {
            KillTimer(hwnd_, settingsSaveTimer_);
        }
        if (hwnd_) {
            DestroyWindow(hwnd_);
        }
    }

    bool MainWindow::Create() {
        // Register window class
        if (!RegisterWindowClass()) {
            return false;
        }

        // Get saved position and size from settings
        const auto& appSettings = settings_->GetSettings();

        int x = CW_USEDEFAULT;
        int y = CW_USEDEFAULT;

        if (appSettings.startUp.windowLeft != 0.0 && appSettings.startUp.windowTop != 0.0) {
            x = static_cast<int>(appSettings.startUp.windowLeft);
            y = static_cast<int>(appSettings.startUp.windowTop);
        }

        if (appSettings.startUp.windowWidth != 0.0 && appSettings.startUp.windowHeight != 0.0) {
            width_ = static_cast<int>(appSettings.startUp.windowWidth);
            height_ = static_cast<int>(appSettings.startUp.windowHeight);

            // Ensure minimum size
            if (width_ < MIN_WINDOW_SIZE) width_ = MIN_WINDOW_SIZE;
            if (height_ < MIN_WINDOW_SIZE) height_ = MIN_WINDOW_SIZE;
        }

        // Create layered window
        DWORD exStyle = WS_EX_LAYERED | WS_EX_TOOLWINDOW;
        if (appSettings.keepOnTop) {
            exStyle |= WS_EX_TOPMOST;
        }

        hwnd_ = CreateWindowEx(
            exStyle,
            WINDOW_CLASS_NAME,
            L"Oro Clock",
            WS_POPUP,
            x, y, width_, height_,
            NULL, NULL, hInstance_, this);

        if (!hwnd_) {
            return false;
        }

        return true;
    }

    void MainWindow::Show() {
        if (hwnd_) {
            ShowWindow(hwnd_, SW_SHOW);
            UpdateWindow(hwnd_);
        }
    }

    void MainWindow::Hide() {
        if (hwnd_) {
            ShowWindow(hwnd_, SW_HIDE);
        }
    }

    bool MainWindow::RegisterWindowClass() {
        WNDCLASSEX wcex = { 0 };
        wcex.cbSize = sizeof(WNDCLASSEX);
        wcex.style = CS_HREDRAW | CS_VREDRAW;
        wcex.lpfnWndProc = StaticWindowProc;
        wcex.cbClsExtra = 0;
        wcex.cbWndExtra = sizeof(MainWindow*);
        wcex.hInstance = hInstance_;
        wcex.hIcon = LoadIcon(hInstance_, MAKEINTRESOURCE(101)); // Will load from resources
        wcex.hCursor = LoadCursor(NULL, IDC_ARROW);
        wcex.hbrBackground = NULL; // No background for layered window
        wcex.lpszMenuName = NULL;
        wcex.lpszClassName = WINDOW_CLASS_NAME;
        wcex.hIconSm = NULL;

        return RegisterClassEx(&wcex) != 0;
    }

    LRESULT CALLBACK MainWindow::StaticWindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
        MainWindow* window = nullptr;

        if (msg == WM_CREATE) {
            CREATESTRUCT* pCreate = reinterpret_cast<CREATESTRUCT*>(lParam);
            window = reinterpret_cast<MainWindow*>(pCreate->lpCreateParams);
            SetWindowLongPtr(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(window));
            window->hwnd_ = hwnd;
        }
        else {
            window = reinterpret_cast<MainWindow*>(GetWindowLongPtr(hwnd, GWLP_USERDATA));
        }

        if (window) {
            return window->WindowProc(msg, wParam, lParam);
        }

        return DefWindowProc(hwnd, msg, wParam, lParam);
    }

    LRESULT MainWindow::WindowProc(UINT msg, WPARAM wParam, LPARAM lParam) {
        switch (msg) {
            case WM_CREATE:
                return OnCreate();

            case WM_DESTROY:
                return OnDestroy();

            case WM_TIMER:
                return OnTimer(wParam);

            case WM_MOUSEMOVE:
                return OnMouseMove(GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam), wParam);

            case WM_MOUSELEAVE:
                return OnMouseLeave();

            case WM_LBUTTONDOWN:
                return OnLButtonDown(GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));

            case WM_LBUTTONUP:
                return OnLButtonUp(GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));

            case WM_CAPTURECHANGED:
                return OnCaptureChanged();

            case WM_NCHITTEST:
                return OnNcHitTest(GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));

            case WM_SIZE:
                return OnSize(LOWORD(lParam), HIWORD(lParam));

            case WM_MOVE:
                return OnMove(GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam));

            case WM_REFRESH_CLOCK:
                // Refresh clock after settings change
                Render();
                return 0;
        }

        return DefWindowProc(hwnd_, msg, wParam, lParam);
    }

    LRESULT MainWindow::OnCreate() {
        // Create off-screen bitmap
        CreateOffscreenBitmap();

        // Create path cache for optimized rendering
        pathCache_ = std::make_unique<PathCache>();

        // Create template factory
        templateFactory_ = std::make_unique<TemplateFactory>();

        // Create clock renderer
        clockRenderer_ = std::make_unique<ClockRenderer>(width_, height_);

        // Create corner buttons and resize thumb
        CreateControls();

        // Start clock timer (update every second)
        clockTimer_ = SetTimer(hwnd_, CLOCK_TIMER_ID, 1000, nullptr);

        // Initial render
        Render();

        return 0;
    }

    LRESULT MainWindow::OnDestroy() {
        PostQuitMessage(0);
        return 0;
    }

    LRESULT MainWindow::OnTimer(UINT_PTR timerId) {
        if (timerId == CLOCK_TIMER_ID) {
            // Update clock and re-render
            clockRenderer_->Update();
            Render();
        }
        else if (timerId == SETTINGS_SAVE_TIMER_ID) {
            // Save settings after debounce delay
            settings_->Save();
            KillTimer(hwnd_, settingsSaveTimer_);
            settingsSaveTimer_ = 0;
        }
        return 0;
    }

    LRESULT MainWindow::OnMouseMove(int x, int y, WPARAM wParam) {
        POINT pt = { x, y };

        // Handle resize dragging
        if (isResizing_) {
            // Convert to screen coordinates
            POINT screenPt = pt;
            ClientToScreen(hwnd_, &screenPt);

            // Calculate delta from start position
            int deltaX = screenPt.x - resizeStartPos_.x;
            int deltaY = screenPt.y - resizeStartPos_.y;

            // Use the larger delta to maintain square aspect ratio
            int delta = max(deltaX, deltaY);

            // Calculate new size
            int newSize = resizeStartSize_.cx + delta;

            // Enforce minimum size
            if (newSize < MIN_WINDOW_SIZE) {
                newSize = MIN_WINDOW_SIZE;
            }

            // Get current window position
            RECT rect;
            GetWindowRect(hwnd_, &rect);

            // Resize window (both width and height to maintain square)
            SetWindowPos(hwnd_, NULL,
                rect.left, rect.top,
                newSize, newSize,
                SWP_NOZORDER | SWP_NOACTIVATE);

            return 0;
        }

        // Track mouse leave for hover effects
        TRACKMOUSEEVENT tme = { 0 };
        tme.cbSize = sizeof(tme);
        tme.dwFlags = TME_LEAVE;
        tme.hwndTrack = hwnd_;
        TrackMouseEvent(&tme);

        // Update button hover states
        bool needsRedraw = false;
        for (auto& button : cornerButtons_) {
            bool wasHovered = button->HitTest(pt);
            button->SetHovered(wasHovered);
            if (wasHovered) {
                needsRedraw = true;
            }
        }

        // Update thumb hover state
        if (cornerThumb_) {
            bool wasHovered = cornerThumb_->HitTest(pt);
            cornerThumb_->SetHovered(wasHovered);
            if (wasHovered) {
                needsRedraw = true;
                SetCursor(LoadCursor(NULL, IDC_SIZENWSE));
            }
            else {
                SetCursor(LoadCursor(NULL, IDC_ARROW));
            }
        }

        if (needsRedraw) {
            Render();
        }

        return 0;
    }

    LRESULT MainWindow::OnMouseLeave() {
        // Clear all hover states
        for (auto& button : cornerButtons_) {
            button->SetHovered(false);
        }
        if (cornerThumb_) {
            cornerThumb_->SetHovered(false);
        }

        Render();
        return 0;
    }

    LRESULT MainWindow::OnLButtonDown(int x, int y) {
        POINT pt = { x, y };

        // Check button clicks
        CornerButton* clickedButton = HitTestButtons(pt);
        if (clickedButton) {
            ButtonIcon icon = clickedButton->GetIcon();
            if (icon == ButtonIcon::Close) {
                // Close application
                DestroyWindow(hwnd_);
                return 0;
            }
            else if (icon == ButtonIcon::Settings) {
                // Open settings dialog
                SettingsDialog dialog(hInstance_, hwnd_, settings_,
                                    templateFactory_.get(), clockRenderer_.get());
                dialog.ShowModal();

                // Re-render after dialog closes (template may have changed)
                Render();
                return 0;
            }
        }

        // Check resize grip
        if (cornerThumb_ && cornerThumb_->HitTest(pt)) {
            // Start resize operation
            isResizing_ = true;

            // Capture mouse
            SetCapture(hwnd_);

            // Convert to screen coordinates
            POINT screenPt = pt;
            ClientToScreen(hwnd_, &screenPt);

            // Store start position and size
            resizeStartPos_ = screenPt;
            resizeStartSize_.cx = width_;
            resizeStartSize_.cy = height_;

            return 0;
        }

        // Otherwise, allow window dragging (handled by WM_NCHITTEST)
        return 0;
    }

    LRESULT MainWindow::OnLButtonUp(int x, int y) {
        UNREFERENCED_PARAMETER(x);
        UNREFERENCED_PARAMETER(y);

        // End resize operation
        if (isResizing_) {
            isResizing_ = false;
            ReleaseCapture();
        }

        return 0;
    }

    LRESULT MainWindow::OnCaptureChanged() {
        // Mouse capture was lost (e.g., Alt+Tab during resize)
        // Cancel any resize operation in progress
        if (isResizing_) {
            isResizing_ = false;
        }

        return 0;
    }

    LRESULT MainWindow::OnNcHitTest(int x, int y) {
        // Convert screen coordinates to client coordinates
        POINT pt = { x, y };
        ScreenToClient(hwnd_, &pt);

        // Check if clicking on buttons or resize grip
        if (HitTestButtons(pt) != nullptr) {
            return HTCLIENT;
        }

        if (cornerThumb_ && cornerThumb_->HitTest(pt)) {
            return HTCLIENT;
        }

        // Allow dragging anywhere else on the clock
        return HTCAPTION;
    }

    LRESULT MainWindow::OnSize(int width, int height) {
        if (width > 0 && height > 0) {
            width_ = width;
            height_ = height;

            // Recreate off-screen bitmap
            CreateOffscreenBitmap();

            // Update renderer size
            if (clockRenderer_) {
                clockRenderer_->SetSize(width_, height_);
            }

            // Update control positions
            UpdateControlPositions();

            // Re-render
            Render();

            // Save size to settings
            SaveWindowSize();
        }

        return 0;
    }

    LRESULT MainWindow::OnMove(int x, int y) {
        // Save position to settings
        SaveWindowPosition();
        return 0;
    }

    void MainWindow::Render() {
        if (!offscreenBitmap_ || !clockRenderer_) {
            return;
        }

        // Create graphics object from bitmap
        Graphics graphics(offscreenBitmap_.get());

        // Clear with transparent background
        graphics.Clear(Color(0, 0, 0, 0));

        // Render clock
        clockRenderer_->Render(graphics);

        // Render corner buttons
        for (auto& button : cornerButtons_) {
            button->Render(graphics);
        }

        // Render resize thumb
        if (cornerThumb_) {
            cornerThumb_->Render(graphics);
        }

        // Update the layered window
        UpdateLayeredWindowFromBitmap();
    }

    void MainWindow::UpdateLayeredWindowFromBitmap() {
        HDC hdcScreen = GetDC(NULL);
        HDC hdcMemory = CreateCompatibleDC(hdcScreen);

        // Get HBITMAP from GDI+ bitmap
        HBITMAP hBitmap;
        Color transparent(0, 0, 0, 0);
        offscreenBitmap_->GetHBITMAP(transparent, &hBitmap);

        HGDIOBJ hOldBitmap = SelectObject(hdcMemory, hBitmap);

        // Get window position
        RECT rect;
        GetWindowRect(hwnd_, &rect);
        POINT ptDst = { rect.left, rect.top };
        SIZE sizeWnd = { width_, height_ };
        POINT ptSrc = { 0, 0 };

        // Blend function for per-pixel alpha
        BLENDFUNCTION blend = { 0 };
        blend.BlendOp = AC_SRC_OVER;
        blend.BlendFlags = 0;
        blend.SourceConstantAlpha = 255;
        blend.AlphaFormat = AC_SRC_ALPHA;

        // Update the layered window
        UpdateLayeredWindow(hwnd_, hdcScreen, &ptDst, &sizeWnd,
                          hdcMemory, &ptSrc, 0, &blend, ULW_ALPHA);

        // Cleanup
        SelectObject(hdcMemory, hOldBitmap);
        DeleteObject(hBitmap);
        DeleteDC(hdcMemory);
        ReleaseDC(NULL, hdcScreen);
    }

    void MainWindow::CreateOffscreenBitmap() {
        offscreenBitmap_ = std::make_unique<Bitmap>(width_, height_, PixelFormat32bppARGB);
    }

    void MainWindow::SaveWindowPosition() {
        RECT rect;
        GetWindowRect(hwnd_, &rect);
        settings_->SetWindowPosition(rect.left, rect.top);
        ScheduleSettingsSave();
    }

    void MainWindow::SaveWindowSize() {
        settings_->SetWindowSize(width_, height_);
        ScheduleSettingsSave();
    }

    void MainWindow::ScheduleSettingsSave() {
        // Debounce: restart timer on each change
        if (settingsSaveTimer_) {
            KillTimer(hwnd_, settingsSaveTimer_);
        }
        settingsSaveTimer_ = SetTimer(hwnd_, SETTINGS_SAVE_TIMER_ID, 500, nullptr);
    }

    void MainWindow::CreateControls() {
        // Calculate control size (1/4 of window size)
        int controlSize = width_ / 4;

        // Create corner buttons with path cache
        auto settingsButton = std::make_unique<CornerButton>(
            CornerType::TopLeft, ButtonIcon::Settings, controlSize, pathCache_.get());
        auto closeButton = std::make_unique<CornerButton>(
            CornerType::TopRight, ButtonIcon::Close, controlSize, pathCache_.get());

        cornerButtons_.push_back(std::move(settingsButton));
        cornerButtons_.push_back(std::move(closeButton));

        // Create resize thumb with path cache
        cornerThumb_ = std::make_unique<CornerThumb>(controlSize, pathCache_.get());

        // Update positions
        UpdateControlPositions();
    }

    void MainWindow::UpdateControlPositions() {
        int controlSize = width_ / 4;

        for (auto& button : cornerButtons_) {
            int x = 0, y = 0;

            switch (button->GetCorner()) {
                case CornerType::TopLeft:
                    x = 0;
                    y = 0;
                    break;
                case CornerType::TopRight:
                    x = width_ - controlSize;
                    y = 0;
                    break;
                case CornerType::BottomLeft:
                    x = 0;
                    y = height_ - controlSize;
                    break;
                case CornerType::BottomRight:
                    x = width_ - controlSize;
                    y = height_ - controlSize;
                    break;
            }

            button->SetBounds(x, y, controlSize);
        }

        if (cornerThumb_) {
            cornerThumb_->SetBounds(width_ - controlSize, height_ - controlSize, controlSize);
        }
    }

    CornerButton* MainWindow::HitTestButtons(POINT pt) {
        for (auto& button : cornerButtons_) {
            if (button->HitTest(pt)) {
                return button.get();
            }
        }
        return nullptr;
    }

} // namespace OroCpp

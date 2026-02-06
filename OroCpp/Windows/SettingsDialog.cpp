#include "SettingsDialog.h"
#include "../Settings/SettingsManager.h"
#include "../Rendering/TemplateFactory.h"
#include "../Rendering/ClockRenderer.h"
#include <commctrl.h>

#pragma comment(lib, "comctl32.lib")

namespace OroCpp {

    const wchar_t* SettingsDialog::DIALOG_CLASS_NAME = L"OroSettingsDialog";

    // Button IDs
    constexpr int IDC_OK = 1001;
    constexpr int IDC_CANCEL = 1002;
    constexpr int IDC_APPLY = 1003;

    SettingsDialog::SettingsDialog(HINSTANCE hInstance, HWND parentHwnd,
                                   SettingsManager* settings,
                                   TemplateFactory* templateFactory,
                                   ClockRenderer* clockRenderer)
        : hInstance_(hInstance)
        , hwnd_(NULL)
        , parentHwnd_(parentHwnd)
        , settings_(settings)
        , templateFactory_(templateFactory)
        , clockRenderer_(clockRenderer)
        , tabControl_(NULL)
        , templatesPage_(NULL)
        , settingsPage_(NULL)
        , aboutPage_(NULL)
        , templateListBox_(NULL)
        , templatePreviewLabel_(NULL)
        , templatePreview_(NULL)
        , keepOnTopCheckbox_(NULL)
        , aboutText_(NULL)
        , okButton_(NULL)
        , cancelButton_(NULL)
        , applyButton_(NULL)
        , currentTab_(0)
        , pendingTemplateName_()
        , pendingKeepOnTop_(false)
        , hasUnsavedChanges_(false)
    {
    }

    SettingsDialog::~SettingsDialog() {
    }

    INT_PTR SettingsDialog::ShowModal() {
        // Register dialog class
        if (!RegisterDialogClass()) {
            return 0;
        }

        // Calculate dialog size (80% of parent size, minimum 400x400)
        RECT parentRect;
        GetWindowRect(parentHwnd_, &parentRect);
        int parentWidth = parentRect.right - parentRect.left;
        int parentHeight = parentRect.bottom - parentRect.top;

        int dialogWidth = max(400, (int)(parentWidth * 0.8));
        int dialogHeight = max(400, (int)(parentHeight * 0.8));

        // Create dialog window
        hwnd_ = CreateWindowEx(
            WS_EX_DLGMODALFRAME | WS_EX_TOPMOST,
            DIALOG_CLASS_NAME,
            L"Settings",
            WS_POPUP | WS_CAPTION | WS_SYSMENU,
            CW_USEDEFAULT, CW_USEDEFAULT,
            dialogWidth, dialogHeight,
            parentHwnd_,
            NULL,
            hInstance_,
            this
        );

        if (!hwnd_) {
            return 0;
        }

        // Initialize dialog
        OnInitDialog();

        // Center dialog on parent
        CenterDialog();

        // Apply circular region
        // ApplyCircularRegion();

        // Show dialog
        ShowWindow(hwnd_, SW_SHOW);
        UpdateWindow(hwnd_);

        // Disable parent window
        EnableWindow(parentHwnd_, FALSE);

        // Modal message loop - runs until window is destroyed
        MSG msg;
        while (GetMessage(&msg, NULL, 0, 0)) {
            // Exit loop if we got WM_QUIT
            if (msg.message == WM_QUIT) {
                // Re-post quit message for parent
                PostQuitMessage((int)msg.wParam);
                break;
            }

            // Exit loop if our dialog window was destroyed
            if (!IsWindow(hwnd_)) {
                break;
            }

            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }

        // Re-enable parent window
        EnableWindow(parentHwnd_, TRUE);
        SetForegroundWindow(parentHwnd_);

        // Cleanup
        if (hwnd_) {
            DestroyWindow(hwnd_);
            hwnd_ = NULL;
        }

        return 1;
    }

    bool SettingsDialog::RegisterDialogClass() {
        WNDCLASSEX wcex = { 0 };
        wcex.cbSize = sizeof(WNDCLASSEX);
        wcex.style = CS_HREDRAW | CS_VREDRAW;
        wcex.lpfnWndProc = (WNDPROC)StaticDialogProc;
        wcex.cbClsExtra = 0;
        wcex.cbWndExtra = sizeof(SettingsDialog*);
        wcex.hInstance = hInstance_;
        wcex.hIcon = NULL;
        wcex.hCursor = LoadCursor(NULL, IDC_ARROW);
        wcex.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
        wcex.lpszMenuName = NULL;
        wcex.lpszClassName = DIALOG_CLASS_NAME;
        wcex.hIconSm = NULL;

        ATOM result = RegisterClassEx(&wcex);
        if (result == 0 && GetLastError() != ERROR_CLASS_ALREADY_EXISTS) {
            return false;
        }
        return true;
    }

    INT_PTR CALLBACK SettingsDialog::StaticDialogProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
        SettingsDialog* dialog = nullptr;

        if (msg == WM_CREATE) {
            CREATESTRUCT* pCreate = reinterpret_cast<CREATESTRUCT*>(lParam);
            dialog = reinterpret_cast<SettingsDialog*>(pCreate->lpCreateParams);
            SetWindowLongPtr(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(dialog));
            dialog->hwnd_ = hwnd;
        }
        else {
            dialog = reinterpret_cast<SettingsDialog*>(GetWindowLongPtr(hwnd, GWLP_USERDATA));
        }

        if (dialog) {
            return dialog->DialogProc(msg, wParam, lParam);
        }

        return DefWindowProc(hwnd, msg, wParam, lParam);
    }

    INT_PTR SettingsDialog::DialogProc(UINT msg, WPARAM wParam, LPARAM lParam) {
        switch (msg) {
            case WM_COMMAND:
                return OnCommand(wParam, lParam);

            case WM_NOTIFY:
                return OnNotify(wParam, lParam);

            case WM_CLOSE:
                return OnClose();

            case WM_DESTROY:
                // Don't call PostQuitMessage - just let the modal loop detect
                // that the window was destroyed using IsWindow()
                return 0;
        }

        return DefWindowProc(hwnd_, msg, wParam, lParam);
    }

    INT_PTR SettingsDialog::OnInitDialog() {
        // Load current settings into pending state
        LoadCurrentSettings();

        // Create tab control
        CreateTabControl();

        // Create tab pages
        CreateTabPages();

        // Create dialog buttons
        CreateDialogButtons();

        // Show first tab
        ShowTabPage(0);

        // Apply button initially disabled
        UpdateApplyButtonState();

        return TRUE;
    }

    INT_PTR SettingsDialog::OnCommand(WPARAM wParam, LPARAM lParam) {
        WORD id = LOWORD(wParam);
        WORD notifyCode = HIWORD(wParam);

        // Dialog buttons
        if (id == IDC_OK && notifyCode == BN_CLICKED) {
            OnOK();
            return TRUE;
        }
        if (id == IDC_CANCEL && notifyCode == BN_CLICKED) {
            OnCancel();
            return TRUE;
        }
        if (id == IDC_APPLY && notifyCode == BN_CLICKED) {
            OnApply();
            return TRUE;
        }

        // Template list box selection
        if ((HWND)lParam == templateListBox_ && notifyCode == LBN_SELCHANGE) {
            OnTemplateSelected();
            return TRUE;
        }

        // Keep on top checkbox
        if ((HWND)lParam == keepOnTopCheckbox_ && notifyCode == BN_CLICKED) {
            OnKeepOnTopChanged();
            return TRUE;
        }

        return FALSE;
    }

    INT_PTR SettingsDialog::OnNotify(WPARAM wParam, LPARAM lParam) {
        NMHDR* nmhdr = reinterpret_cast<NMHDR*>(lParam);

        // Tab control selection changed
        if (nmhdr->hwndFrom == tabControl_ && nmhdr->code == TCN_SELCHANGE) {
            int tabIndex = TabCtrl_GetCurSel(tabControl_);
            ShowTabPage(tabIndex);
            return TRUE;
        }

        return FALSE;
    }

    INT_PTR SettingsDialog::OnClose() {
        // Close dialog by destroying the window
        // This will trigger WM_DESTROY and exit the modal loop
        DestroyWindow(hwnd_);
        return TRUE;
    }

    void SettingsDialog::CreateTabControl() {
        // Get client area
        RECT clientRect;
        GetClientRect(hwnd_, &clientRect);

        // Create tab control
        tabControl_ = CreateWindowEx(
            0,
            WC_TABCONTROL,
            L"",
            WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS,
            10, 10,
            clientRect.right - 20,
            clientRect.bottom - 60,
            hwnd_,
            NULL,
            hInstance_,
            NULL
        );

        // Add tabs
        TCITEM tie = { 0 };
        tie.mask = TCIF_TEXT;

        tie.pszText = (LPWSTR)L"Templates";
        TabCtrl_InsertItem(tabControl_, 0, &tie);

        tie.pszText = (LPWSTR)L"Settings";
        TabCtrl_InsertItem(tabControl_, 1, &tie);

        tie.pszText = (LPWSTR)L"About";
        TabCtrl_InsertItem(tabControl_, 2, &tie);
    }

    void SettingsDialog::CreateTabPages() {
        CreateTemplatesPage();
        CreateSettingsPage();
        CreateAboutPage();
    }

    void SettingsDialog::ShowTabPage(int tabIndex) {
        // Hide all pages and their controls
        if (templatesPage_) ShowWindow(templatesPage_, SW_HIDE);
        if (templateListBox_) ShowWindow(templateListBox_, SW_HIDE);
        if (templatePreviewLabel_) ShowWindow(templatePreviewLabel_, SW_HIDE);
        if (templatePreview_) ShowWindow(templatePreview_, SW_HIDE);

        if (settingsPage_) ShowWindow(settingsPage_, SW_HIDE);
        if (keepOnTopCheckbox_) ShowWindow(keepOnTopCheckbox_, SW_HIDE);

        if (aboutPage_) ShowWindow(aboutPage_, SW_HIDE);

        // Show selected page and its controls
        currentTab_ = tabIndex;
        switch (tabIndex) {
            case 0:
                if (templatesPage_) ShowWindow(templatesPage_, SW_SHOW);
                if (templateListBox_) ShowWindow(templateListBox_, SW_SHOW);
                if (templatePreviewLabel_) ShowWindow(templatePreviewLabel_, SW_SHOW);
                if (templatePreview_) ShowWindow(templatePreview_, SW_SHOW);
                break;
            case 1:
                if (settingsPage_) ShowWindow(settingsPage_, SW_SHOW);
                if (keepOnTopCheckbox_) ShowWindow(keepOnTopCheckbox_, SW_SHOW);
                break;
            case 2:
                if (aboutPage_) ShowWindow(aboutPage_, SW_SHOW);
                break;
        }
    }

    void SettingsDialog::CreateTemplatesPage() {
        // Get tab control display area
        RECT tabRect;
        GetWindowRect(tabControl_, &tabRect);
        ScreenToClient(hwnd_, (LPPOINT)&tabRect.left);
        ScreenToClient(hwnd_, (LPPOINT)&tabRect.right);
        TabCtrl_AdjustRect(tabControl_, FALSE, &tabRect);

        // Create container for templates page
        templatesPage_ = CreateWindowEx(
            0,
            L"STATIC",
            L"",
            WS_CHILD | SS_LEFT,
            tabRect.left, tabRect.top,
            tabRect.right - tabRect.left,
            tabRect.bottom - tabRect.top,
            hwnd_,
            NULL,
            hInstance_,
            NULL
        );

        // Create template list box (child of dialog, not page, so WM_COMMAND reaches us)
        templateListBox_ = CreateWindowEx(
            WS_EX_CLIENTEDGE,
            L"LISTBOX",
            L"",
            WS_CHILD | WS_VISIBLE | WS_VSCROLL | LBS_NOTIFY,
            tabRect.left + 10, tabRect.top + 10,
            200, 300,
            hwnd_,  // Direct child of dialog, not page
            NULL,
            hInstance_,
            NULL
        );

        // Populate template list
        PopulateTemplateList();

        // Create label for preview
        templatePreviewLabel_ = CreateWindowEx(
            0,
            L"STATIC",
            L"Preview:",
            WS_CHILD | WS_VISIBLE | SS_LEFT,
            tabRect.left + 230, tabRect.top + 10,
            150, 20,
            hwnd_,  // Direct child of dialog
            NULL,
            hInstance_,
            NULL
        );

        // Create preview area
        templatePreview_ = CreateWindowEx(
            WS_EX_CLIENTEDGE,
            L"STATIC",
            L"",
            WS_CHILD | WS_VISIBLE | SS_CENTER | SS_NOTIFY,
            tabRect.left + 230, tabRect.top + 35,
            200, 200,
            hwnd_,  // Direct child of dialog
            NULL,
            hInstance_,
            NULL
        );
    }

    void SettingsDialog::CreateSettingsPage() {
        // Get tab control display area
        RECT tabRect;
        GetWindowRect(tabControl_, &tabRect);
        ScreenToClient(hwnd_, (LPPOINT)&tabRect.left);
        ScreenToClient(hwnd_, (LPPOINT)&tabRect.right);
        TabCtrl_AdjustRect(tabControl_, FALSE, &tabRect);

        // Create container for settings page
        settingsPage_ = CreateWindowEx(
            0,
            L"STATIC",
            L"",
            WS_CHILD | SS_LEFT,
            tabRect.left, tabRect.top,
            tabRect.right - tabRect.left,
            tabRect.bottom - tabRect.top,
            hwnd_,
            NULL,
            hInstance_,
            NULL
        );

        // Create keep on top checkbox (child of dialog, not page, so WM_COMMAND reaches us)
        keepOnTopCheckbox_ = CreateWindowEx(
            0,
            L"BUTTON",
            L"Keep window on top",
            WS_CHILD | WS_VISIBLE | BS_AUTOCHECKBOX,
            tabRect.left + 20, tabRect.top + 20,
            200, 25,
            hwnd_,  // Direct child of dialog, not page
            NULL,
            hInstance_,
            NULL
        );

        // Set checkbox state from pending settings
        Button_SetCheck(keepOnTopCheckbox_, pendingKeepOnTop_ ? BST_CHECKED : BST_UNCHECKED);
    }

    void SettingsDialog::CreateAboutPage() {
        // Get tab control display area
        RECT tabRect;
        GetWindowRect(tabControl_, &tabRect);
        ScreenToClient(hwnd_, (LPPOINT)&tabRect.left);
        ScreenToClient(hwnd_, (LPPOINT)&tabRect.right);
        TabCtrl_AdjustRect(tabControl_, FALSE, &tabRect);

        // Create container for about page
        aboutPage_ = CreateWindowEx(
            0,
            L"STATIC",
            L"",
            WS_CHILD | SS_LEFT,
            tabRect.left, tabRect.top,
            tabRect.right - tabRect.left,
            tabRect.bottom - tabRect.top,
            hwnd_,
            NULL,
            hInstance_,
            NULL
        );

        // Create about text
        std::wstring aboutText =
            L"Oro Clock\r\n"
            L"\r\n"
            L"A beautiful analog clock for Windows\r\n"
            L"\r\n"
            L"Author: Dust in the Wind\r\n"
            L"Copyright \u00A9 2010-2025\r\n"
            L"\r\n"
            L"License: GNU General Public License v3.0\r\n"
            L"\r\n"
            L"C++ Port Information:\r\n"
            L"Ported from WPF to native C++ using GDI+\r\n"
            L"and Windows API for maximum performance.";

        aboutText_ = CreateWindowEx(
            0,
            L"STATIC",
            aboutText.c_str(),
            WS_CHILD | WS_VISIBLE | SS_LEFT,
            20, 20,
            tabRect.right - tabRect.left - 40,
            tabRect.bottom - tabRect.top - 40,
            aboutPage_,
            NULL,
            hInstance_,
            NULL
        );
    }

    void SettingsDialog::PopulateTemplateList() {
        if (!templateListBox_ || !templateFactory_) {
            return;
        }

        // Get available templates
        auto templateNames = templateFactory_->GetTemplateNames();

        // Add templates to list box
        for (const auto& name : templateNames) {
            SendMessage(templateListBox_, LB_ADDSTRING, 0, (LPARAM)name.c_str());
        }

        // Select pending template
        int index = 0;
        for (const auto& name : templateNames) {
            if (name == pendingTemplateName_) {
                SendMessage(templateListBox_, LB_SETCURSEL, index, 0);
                break;
            }
            index++;
        }
    }

    void SettingsDialog::OnTemplateSelected() {
        if (!templateListBox_) {
            return;
        }

        // Get selected template name
        int selectedIndex = (int)SendMessage(templateListBox_, LB_GETCURSEL, 0, 0);
        if (selectedIndex == LB_ERR) {
            return;
        }

        wchar_t templateName[256];
        SendMessage(templateListBox_, LB_GETTEXT, selectedIndex, (LPARAM)templateName);

        // Update pending template name
        pendingTemplateName_ = templateName;
        hasUnsavedChanges_ = true;
        UpdateApplyButtonState();

        // Trigger preview update (if needed)
        if (templatePreview_) {
            InvalidateRect(templatePreview_, NULL, TRUE);
        }
    }

    void SettingsDialog::OnKeepOnTopChanged() {
        if (!keepOnTopCheckbox_) {
            return;
        }

        // Get checkbox state
        bool checked = (Button_GetCheck(keepOnTopCheckbox_) == BST_CHECKED);

        // Update pending state
        pendingKeepOnTop_ = checked;
        hasUnsavedChanges_ = true;
        UpdateApplyButtonState();
    }

    void SettingsDialog::RenderTemplatePreview(HDC hdc) {
        // TODO: Render a small preview of the selected template
        // This would require creating a small off-screen bitmap and
        // rendering the clock template to it
        UNREFERENCED_PARAMETER(hdc);
    }

    void SettingsDialog::CenterDialog() {
        if (!hwnd_ || !parentHwnd_) {
            return;
        }

        // Get parent window rect
        RECT parentRect;
        GetWindowRect(parentHwnd_, &parentRect);

        // Get dialog rect
        RECT dialogRect;
        GetWindowRect(hwnd_, &dialogRect);

        int dialogWidth = dialogRect.right - dialogRect.left;
        int dialogHeight = dialogRect.bottom - dialogRect.top;

        // Calculate centered position
        int x = parentRect.left + ((parentRect.right - parentRect.left) - dialogWidth) / 2;
        int y = parentRect.top + ((parentRect.bottom - parentRect.top) - dialogHeight) / 2;

        // Move dialog
        SetWindowPos(hwnd_, NULL, x, y, 0, 0, SWP_NOSIZE | SWP_NOZORDER);
    }

    void SettingsDialog::ApplyCircularRegion() {
        if (!hwnd_) {
            return;
        }

        // Get window size
        RECT rect;
        GetClientRect(hwnd_, &rect);
        int width = rect.right - rect.left;
        int height = rect.bottom - rect.top;

        // Create circular region
        int diameter = min(width, height);
        int x = (width - diameter) / 2;
        int y = (height - diameter) / 2;

        HRGN hRgn = CreateEllipticRgn(x, y, x + diameter, y + diameter);
        if (hRgn) {
            SetWindowRgn(hwnd_, hRgn, TRUE);
            // Note: Don't delete the region, Windows owns it now
        }
    }

    void SettingsDialog::CreateDialogButtons() {
        // Get client area
        RECT clientRect;
        GetClientRect(hwnd_, &clientRect);

        int buttonWidth = 80;
        int buttonHeight = 25;
        int buttonSpacing = 10;
        int bottomMargin = 15;

        int y = clientRect.bottom - bottomMargin - buttonHeight;

        // OK button (right-most)
        int okX = clientRect.right - bottomMargin - buttonWidth;
        okButton_ = CreateWindowEx(
            0,
            L"BUTTON",
            L"OK",
            WS_CHILD | WS_VISIBLE | BS_DEFPUSHBUTTON,
            okX, y,
            buttonWidth, buttonHeight,
            hwnd_,
            (HMENU)IDC_OK,
            hInstance_,
            NULL
        );

        // Cancel button (left of OK)
        int cancelX = okX - buttonSpacing - buttonWidth;
        cancelButton_ = CreateWindowEx(
            0,
            L"BUTTON",
            L"Cancel",
            WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
            cancelX, y,
            buttonWidth, buttonHeight,
            hwnd_,
            (HMENU)IDC_CANCEL,
            hInstance_,
            NULL
        );

        // Apply button (left of Cancel)
        int applyX = cancelX - buttonSpacing - buttonWidth;
        applyButton_ = CreateWindowEx(
            0,
            L"BUTTON",
            L"Apply",
            WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
            applyX, y,
            buttonWidth, buttonHeight,
            hwnd_,
            (HMENU)IDC_APPLY,
            hInstance_,
            NULL
        );
    }

    void SettingsDialog::LoadCurrentSettings() {
        // Load current template
        if (clockRenderer_ && clockRenderer_->GetTemplate()) {
            pendingTemplateName_ = clockRenderer_->GetTemplate()->GetName();
        }
        else if (templateFactory_) {
            pendingTemplateName_ = templateFactory_->GetDefaultTemplateName();
        }

        // Load current keep on top setting
        if (settings_) {
            pendingKeepOnTop_ = settings_->GetSettings().keepOnTop;
        }

        hasUnsavedChanges_ = false;
    }

    void SettingsDialog::ApplySettings() {
        if (!settings_ || !clockRenderer_ || !templateFactory_) {
            return;
        }

        // Apply template change
        auto newTemplate = templateFactory_->CreateTemplate(pendingTemplateName_);
        if (newTemplate) {
            clockRenderer_->SetTemplate(std::move(newTemplate));
            settings_->SetClockTemplate(pendingTemplateName_);
        }

        // Apply keep on top setting
        settings_->SetKeepOnTop(pendingKeepOnTop_);

        // Update parent window topmost state
        HWND hwndInsertAfter = pendingKeepOnTop_ ? HWND_TOPMOST : HWND_NOTOPMOST;
        SetWindowPos(parentHwnd_, hwndInsertAfter, 0, 0, 0, 0,
                    SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);

        // Save settings
        settings_->Save();

        // Tell main window to re-render the clock with new template
        SendMessage(parentHwnd_, WM_REFRESH_CLOCK, 0, 0);

        hasUnsavedChanges_ = false;
        UpdateApplyButtonState();
    }

    void SettingsDialog::OnOK() {
        // Apply changes and close
        if (hasUnsavedChanges_) {
            ApplySettings();
        }
        DestroyWindow(hwnd_);
    }

    void SettingsDialog::OnCancel() {
        // Close without applying changes
        DestroyWindow(hwnd_);
    }

    void SettingsDialog::OnApply() {
        // Apply changes but keep dialog open
        ApplySettings();
    }

    void SettingsDialog::UpdateApplyButtonState() {
        if (applyButton_) {
            EnableWindow(applyButton_, hasUnsavedChanges_ ? TRUE : FALSE);
        }
    }

} // namespace OroCpp

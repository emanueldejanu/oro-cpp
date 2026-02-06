#pragma once
#include "../Common.h"

namespace OroCpp {

    class SettingsManager;
    class TemplateFactory;
    class ClockRenderer;

    /// <summary>
    /// Settings dialog with tabs for Templates, Settings, and About
    /// </summary>
    class SettingsDialog {
    public:
        SettingsDialog(HINSTANCE hInstance, HWND parentHwnd,
                      SettingsManager* settings,
                      TemplateFactory* templateFactory,
                      ClockRenderer* clockRenderer);
        ~SettingsDialog();

        /// <summary>
        /// Show the dialog modally
        /// </summary>
        INT_PTR ShowModal();

    private:
        HINSTANCE hInstance_;
        HWND hwnd_;
        HWND parentHwnd_;
        SettingsManager* settings_;
        TemplateFactory* templateFactory_;
        ClockRenderer* clockRenderer_;

        // Tab control and pages
        HWND tabControl_;
        HWND templatesPage_;
        HWND settingsPage_;
        HWND aboutPage_;

        // Templates page controls
        HWND templateListBox_;
        HWND templatePreviewLabel_;
        HWND templatePreview_;

        // Settings page controls
        HWND keepOnTopCheckbox_;

        // About page controls
        HWND aboutText_;

        // Dialog buttons
        HWND okButton_;
        HWND cancelButton_;
        HWND applyButton_;

        // Current selected tab
        int currentTab_;

        // Temporary state (pending changes)
        std::wstring pendingTemplateName_;
        bool pendingKeepOnTop_;
        bool hasUnsavedChanges_;

        // Window class registration
        static const wchar_t* DIALOG_CLASS_NAME;
        bool RegisterDialogClass();

        // Dialog procedure
        static INT_PTR CALLBACK StaticDialogProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
        INT_PTR DialogProc(UINT msg, WPARAM wParam, LPARAM lParam);

        // Message handlers
        INT_PTR OnInitDialog();
        INT_PTR OnCommand(WPARAM wParam, LPARAM lParam);
        INT_PTR OnNotify(WPARAM wParam, LPARAM lParam);
        INT_PTR OnClose();

        // Tab management
        void CreateTabControl();
        void CreateTabPages();
        void ShowTabPage(int tabIndex);

        // Templates page
        void CreateTemplatesPage();
        void PopulateTemplateList();
        void OnTemplateSelected();
        void RenderTemplatePreview(HDC hdc);

        // Settings page
        void CreateSettingsPage();
        void OnKeepOnTopChanged();

        // About page
        void CreateAboutPage();

        // Dialog buttons
        void CreateDialogButtons();
        void OnOK();
        void OnCancel();
        void OnApply();
        void UpdateApplyButtonState();

        // Helper methods
        void CenterDialog();
        void ApplyCircularRegion();
        void LoadCurrentSettings();
        void ApplySettings();
    };

} // namespace OroCpp

#include "../Common.h"
#include "Application.h"

/// <summary>
/// Windows application entry point
/// </summary>
int APIENTRY wWinMain(
    _In_ HINSTANCE hInstance,
    _In_opt_ HINSTANCE hPrevInstance,
    _In_ LPWSTR lpCmdLine,
    _In_ int nCmdShow)
{
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);
    UNREFERENCED_PARAMETER(nCmdShow);

    // Create application instance
    OroCpp::Application app(hInstance);

    // Initialize application
    if (!app.Initialize()) {
        return 1;
    }

    // Run message loop
    int exitCode = app.Run();

    // Cleanup is handled by Application destructor
    return exitCode;
}

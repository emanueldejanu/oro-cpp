#pragma once

// Common header file with shared includes and definitions
// Include this in all source files

// Windows Headers
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <windowsx.h>
#include <commctrl.h>
#include <shlwapi.h>

// GDI+ Headers
#include <gdiplus.h>
#pragma comment(lib, "gdiplus.lib")
#pragma comment(lib, "comctl32.lib")
#pragma comment(lib, "shlwapi.lib")

// Standard Library
#include <memory>
#include <string>
#include <vector>
#include <functional>
#include <optional>
#include <cmath>
#include <fstream>
#include <chrono>
#include <unordered_map>

// JSON Library
#include "../../ThirdParty/nlohmann/json.hpp"

// Common namespaces
using namespace Gdiplus;
using json = nlohmann::json;

// Common type aliases
using WString = std::wstring;
using String = std::string;

// Constants
constexpr int DEFAULT_WINDOW_WIDTH = 400;
constexpr int DEFAULT_WINDOW_HEIGHT = 400;
constexpr int MIN_WINDOW_SIZE = 100;
constexpr int CLOCK_TIMER_ID = 1;
constexpr int SETTINGS_SAVE_TIMER_ID = 2;

// Custom window messages
constexpr UINT WM_REFRESH_CLOCK = WM_USER + 1;

// Helper macros
#define SAFE_DELETE(p) { if(p) { delete (p); (p) = nullptr; } }
#define SAFE_RELEASE(p) { if(p) { (p)->Release(); (p) = nullptr; } }

// Forward declarations
namespace OroCpp {
    class MainWindow;
    class SettingsManager;
    class ClockRenderer;
    class ClockTemplate;
}

# OroCpp - C++ Port of OroWpf Clock Application

This is a native C++ implementation of the OroWpf analog clock application using GDI+ and Windows API.

## Prerequisites

- **Visual Studio 2026** (or Visual Studio 2022)
- **Windows SDK 10.0** (latest)
- **C++20 or C++23** compiler support

## Project Setup Instructions

### Step 1: Create Visual Studio Solution

1. Open Visual Studio 2026
2. Create a new project:
   - **Template**: Windows Desktop Application (C++)
   - **Project name**: OroCpp
   - **Location**: `C:\Work\Playground\oro-wpf\cpp-port\`
   - **Solution name**: OroCpp
3. Click **Create**

### Step 2: Configure Project Properties

Right-click on the OroCpp project → Properties:

#### General
- **Configuration**: All Configurations
- **Platform**: All Platforms
- **C++ Language Standard**: C++20 (or C++23)
- **Character Set**: Use Unicode Character Set

#### C/C++ → General
- **Additional Include Directories**: Add `$(ProjectDir)..\ThirdParty`

#### C/C++ → Language
- **C++ Language Standard**: ISO C++20 Standard (/std:c++20)

#### C/C++ → Precompiled Headers
- **Precompiled Header**: Not Using Precompiled Headers (for now)

#### C/C++ → Advanced
- **Disable Specific Warnings**: (optional)

#### Linker → System
- **SubSystem**: Windows (/SUBSYSTEM:WINDOWS)

#### Linker → Input
- **Additional Dependencies**: Add the following:
  ```
  gdiplus.lib
  comctl32.lib
  shlwapi.lib
  ```

#### Linker → Advanced
- **Entry Point**: wWinMainCRTStartup

### Step 3: Add Source Files to Project

In Visual Studio Solution Explorer, create the following folder structure and add the provided files:

```
OroCpp/
├── Main/
│   ├── WinMain.cpp
│   ├── Application.h
│   ├── Application.cpp
│   └── Resources.rc
├── Windows/
│   ├── MainWindow.h
│   ├── MainWindow.cpp
│   ├── SettingsDialog.h
│   ├── SettingsDialog.cpp
│   ├── WindowBase.h
│   └── WindowBase.cpp
├── Controls/
│   ├── CornerButton.h
│   ├── CornerButton.cpp
│   ├── CornerThumb.h
│   ├── CornerThumb.cpp
│   ├── TabControl.h
│   └── TabControl.cpp
├── Rendering/
│   ├── GdiRenderer.h
│   ├── GdiRenderer.cpp
│   ├── ClockRenderer.h
│   ├── ClockRenderer.cpp
│   ├── ClockTemplate.h
│   ├── ClockTemplate.cpp
│   ├── DefaultTemplate.h
│   ├── DefaultTemplate.cpp
│   ├── TemplateFactory.h
│   └── TemplateFactory.cpp
├── Geometry/
│   ├── CornerShape.h
│   ├── CornerShape.cpp
│   ├── CircleTouch.h
│   ├── CircleTouch.cpp
│   ├── GeometryUtils.h
│   └── GeometryUtils.cpp
├── Settings/
│   ├── SettingsManager.h
│   ├── SettingsManager.cpp
│   ├── AppSettings.h
│   ├── AppSettings.cpp
│   ├── JsonSerializer.h
│   └── JsonSerializer.cpp
├── Core/
│   ├── Timer.h
│   ├── Timer.cpp
│   ├── Event.h
│   ├── ServiceLocator.h
│   └── ServiceLocator.cpp
└── Utils/
    ├── GdiUtils.h
    ├── GdiUtils.cpp
    ├── WindowUtils.h
    ├── WindowUtils.cpp
    ├── MathUtils.h
    └── MathUtils.cpp
```

**Tip**: In Solution Explorer, right-click on OroCpp project → Add → New Filter to create folders.

### Step 4: Download nlohmann/json Library

1. Go to https://github.com/nlohmann/json/releases
2. Download the latest `json.hpp` (v3.11.2 or later)
3. Place it in: `cpp-port\ThirdParty\nlohmann\json.hpp`

### Step 5: Copy Application Icon

Copy the application icon from the WPF project:
```
cp sources/OroWpf/app.ico cpp-port/OroCpp/Main/app.ico
```

### Step 6: Create Application Manifest

Create `Main/OroCpp.manifest` with DPI awareness settings (see provided template).

### Step 7: Build and Run

1. Set configuration to **Release** or **Debug**
2. Set platform to **x64** (recommended) or **Win32**
3. Build Solution (Ctrl+Shift+B)
4. Run (F5)

## Directory Structure

```
cpp-port/
├── OroCpp/                     # Main application source code
│   ├── Main/                   # Application entry point
│   ├── Windows/                # Window classes
│   ├── Controls/               # Custom controls (buttons, thumb)
│   ├── Rendering/              # Clock rendering engine
│   ├── Geometry/               # Geometric calculations
│   ├── Settings/               # Settings persistence
│   ├── Core/                   # Core utilities (timer, events)
│   └── Utils/                  # Helper utilities
├── ThirdParty/                 # External dependencies
│   └── nlohmann/
│       └── json.hpp           # JSON library (header-only)
└── README.md                   # This file
```

## Dependencies

### Required Libraries (Linked)
- **gdiplus.lib** - GDI+ graphics library
- **comctl32.lib** - Windows Common Controls
- **shlwapi.lib** - Shell path utilities

### External Libraries
- **nlohmann/json** - JSON for Modern C++ (header-only, MIT license)

## Build Configurations

### Debug
- Optimization: Disabled
- Debug Info: Full
- Runtime Library: Multi-threaded Debug DLL (/MDd)

### Release
- Optimization: Maximize Speed (/O2)
- Debug Info: None
- Runtime Library: Multi-threaded DLL (/MD)
- Link Time Code Generation: Use LTCG

## Notes

- The project uses Unicode character set (UNICODE, _UNICODE defined)
- Minimum Windows version: Windows 10
- GDI+ is initialized in WinMain before window creation
- All GDI+ objects use RAII wrappers for automatic cleanup

## License

GNU GPL v3.0 (same as original OroWpf project)

## Original Project

This is a C++ port of: https://github.com/lastunicorn/Oro (or original repo location)

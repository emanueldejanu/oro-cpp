#pragma once

namespace OroCpp {

    /// <summary>
    /// Defines the corner position types for corner buttons and controls
    /// </summary>
    enum class CornerType {
        TopLeft,
        TopRight,
        BottomLeft,
        BottomRight
    };

    /// <summary>
    /// Button icon types
    /// </summary>
    enum class ButtonIcon {
        None,
        Settings,  // Gear icon
        Close,     // X icon
        Resize     // Resize grip
    };

} // namespace OroCpp

#pragma once
#include "../Common.h"
#include "../Core/CornerType.h"

namespace OroCpp {

    class PathCache;

    /// <summary>
    /// Corner button control (Settings, Close buttons)
    /// </summary>
    class CornerButton {
    public:
        CornerButton(CornerType corner, ButtonIcon icon, int size, PathCache* pathCache = nullptr);
        ~CornerButton();

        /// <summary>
        /// Render the button
        /// </summary>
        void Render(Graphics& graphics);

        /// <summary>
        /// Hit test - check if point is inside button
        /// </summary>
        bool HitTest(POINT pt) const;

        /// <summary>
        /// Set hover state
        /// </summary>
        void SetHovered(bool hovered);

        /// <summary>
        /// Get corner type
        /// </summary>
        CornerType GetCorner() const { return corner_; }

        /// <summary>
        /// Get icon type
        /// </summary>
        ButtonIcon GetIcon() const { return icon_; }

        /// <summary>
        /// Set position and size
        /// </summary>
        void SetBounds(int x, int y, int size);

    private:
        CornerType corner_;
        ButtonIcon icon_;
        int x_;
        int y_;
        int size_;
        bool hovered_;
        PathCache* pathCache_;

        void DrawIcon(Graphics& graphics, RectF bounds);
        void DrawSettingsIcon(Graphics& graphics, RectF bounds);
        void DrawCloseIcon(Graphics& graphics, RectF bounds);
    };

} // namespace OroCpp

#include "CornerButton.h"
#include "../Geometry/CornerShape.h"
#include "../Utils/GdiUtils.h"

namespace OroCpp {

    CornerButton::CornerButton(CornerType corner, ButtonIcon icon, int size, PathCache* pathCache)
        : corner_(corner)
        , icon_(icon)
        , x_(0)
        , y_(0)
        , size_(size)
        , hovered_(false)
        , pathCache_(pathCache)
    {
    }

    CornerButton::~CornerButton() {
    }

    void CornerButton::Render(Graphics& graphics) {
        // Calculate opacity based on hover state
        int alpha = hovered_ ? 200 : 128;

        GraphicsPath* path = nullptr;
        std::unique_ptr<GraphicsPath> tempPath;

        // Use cached path if available, otherwise create new one
        if (pathCache_) {
            path = pathCache_->GetCornerPath(corner_, static_cast<REAL>(size_), 0.1);
        }
        else {
            // Fallback: create path on the fly
            CornerShape cornerShape(corner_, 0.1);
            tempPath = std::make_unique<GraphicsPath>();
            cornerShape.GeneratePathScaled(*tempPath, static_cast<REAL>(size_));
            path = tempPath.get();
        }

        if (!path) {
            return; // Safety check
        }

        // Clone and translate path to button position
        GraphicsPath transformedPath;
        transformedPath.AddPath(path, FALSE);

        Matrix translateMatrix;
        translateMatrix.Translate(static_cast<REAL>(x_), static_cast<REAL>(y_));
        transformedPath.Transform(&translateMatrix);

        // Draw semi-transparent background with proper corner shape
        SolidBrush bgBrush(Color(alpha, 80, 80, 80));
        graphics.FillPath(&bgBrush, &transformedPath);

        // Draw border
        Pen borderPen(Color(alpha, 120, 120, 120), 1.5f);
        graphics.DrawPath(&borderPen, &transformedPath);

        // Draw icon in center of quarter-circle
        RectF bounds(static_cast<REAL>(x_), static_cast<REAL>(y_),
                     static_cast<REAL>(size_), static_cast<REAL>(size_));
        DrawIcon(graphics, bounds);
    }

    bool CornerButton::HitTest(POINT pt) const {
        GraphicsPath* cachedPath = nullptr;
        std::unique_ptr<GraphicsPath> tempPath;

        // Use cached path if available
        if (pathCache_) {
            cachedPath = pathCache_->GetCornerPath(corner_, static_cast<REAL>(size_), 0.1);
        }
        else {
            // Fallback: create path on the fly
            CornerShape cornerShape(corner_, 0.1);
            tempPath = std::make_unique<GraphicsPath>();
            cornerShape.GeneratePathScaled(*tempPath, static_cast<REAL>(size_));
            cachedPath = tempPath.get();
        }

        if (!cachedPath) {
            return false; // Safety check
        }

        // Clone and translate to test position
        GraphicsPath testPath;
        testPath.AddPath(cachedPath, FALSE);

        Matrix translateMatrix;
        translateMatrix.Translate(static_cast<REAL>(x_), static_cast<REAL>(y_));
        testPath.Transform(&translateMatrix);

        // Test if point is inside path
        return testPath.IsVisible((INT)pt.x, (INT)pt.y) == TRUE;
    }

    void CornerButton::SetHovered(bool hovered) {
        hovered_ = hovered;
    }

    void CornerButton::SetBounds(int x, int y, int size) {
        x_ = x;
        y_ = y;
        size_ = size;
    }

    void CornerButton::DrawIcon(Graphics& graphics, RectF bounds) {
        switch (icon_) {
            case ButtonIcon::Settings:
                DrawSettingsIcon(graphics, bounds);
                break;
            case ButtonIcon::Close:
                DrawCloseIcon(graphics, bounds);
                break;
            default:
                break;
        }
    }

    void CornerButton::DrawSettingsIcon(Graphics& graphics, RectF bounds) {
        // Draw a simple gear icon placeholder
        Pen pen(Color(255, 255, 255, 255), 2.0f);

        REAL centerX = bounds.X + bounds.Width / 3.0f;
        REAL centerY = bounds.Y + bounds.Height / 3.0f;
        REAL radius = bounds.Width / 6.0f;

        graphics.DrawEllipse(&pen, centerX - radius, centerY - radius, radius * 2, radius * 2);
    }

    void CornerButton::DrawCloseIcon(Graphics& graphics, RectF bounds) {
        // Draw an X icon
        Pen pen(Color(255, 255, 255, 255), 2.0f);

        REAL centerX = bounds.X + bounds.Width / 3.0f;
        REAL centerY = bounds.Y + bounds.Height / 3.0f;
        REAL size = bounds.Width / 4.0f;

        graphics.DrawLine(&pen,
            centerX - size/2, centerY - size/2,
            centerX + size/2, centerY + size/2);
        graphics.DrawLine(&pen,
            centerX + size/2, centerY - size/2,
            centerX - size/2, centerY + size/2);
    }

} // namespace OroCpp

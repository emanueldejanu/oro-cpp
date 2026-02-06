#include "CornerThumb.h"
#include "../Geometry/CornerShape.h"
#include "../Utils/GdiUtils.h"

namespace OroCpp {

    CornerThumb::CornerThumb(int size, PathCache* pathCache)
        : x_(0)
        , y_(0)
        , size_(size)
        , hovered_(false)
        , pathCache_(pathCache)
    {
    }

    CornerThumb::~CornerThumb() {
    }

    void CornerThumb::Render(Graphics& graphics) {
        // Calculate opacity based on hover state
        int alpha = hovered_ ? 200 : 128;

        GraphicsPath* path = nullptr;
        std::unique_ptr<GraphicsPath> tempPath;

        // Use cached path if available, otherwise create new one
        if (pathCache_) {
            path = pathCache_->GetCornerPath(CornerType::BottomRight, static_cast<REAL>(size_), 0.1);
        }
        else {
            // Fallback: create path on the fly
            CornerShape cornerShape(CornerType::BottomRight, 0.1);
            tempPath = std::make_unique<GraphicsPath>();
            cornerShape.GeneratePathScaled(*tempPath, static_cast<REAL>(size_));
            path = tempPath.get();
        }

        if (!path) {
            return; // Safety check
        }

        // Clone and translate path to thumb position
        GraphicsPath transformedPath;
        transformedPath.AddPath(path, FALSE);

        Matrix translateMatrix;
        translateMatrix.Translate(static_cast<REAL>(x_), static_cast<REAL>(y_));
        transformedPath.Transform(&translateMatrix);

        // Draw semi-transparent background
        SolidBrush bgBrush(Color(alpha, 80, 80, 80));
        graphics.FillPath(&bgBrush, &transformedPath);

        // Draw border
        Pen borderPen(Color(alpha, 120, 120, 120), 1.5f);
        graphics.DrawPath(&borderPen, &transformedPath);

        // Draw resize grip lines
        Pen gripPen(Color(255, 200, 200, 200), 1.5f);
        REAL centerX = static_cast<REAL>(x_) + size_ * 0.7f;
        REAL centerY = static_cast<REAL>(y_) + size_ * 0.7f;

        for (int i = 0; i < 3; i++) {
            REAL offset = i * 5.0f;
            graphics.DrawLine(&gripPen,
                centerX + offset, centerY + 15,
                centerX + 15, centerY + offset);
        }
    }

    bool CornerThumb::HitTest(POINT pt) const {
        GraphicsPath* cachedPath = nullptr;
        std::unique_ptr<GraphicsPath> tempPath;

        // Use cached path if available
        if (pathCache_) {
            cachedPath = pathCache_->GetCornerPath(CornerType::BottomRight, static_cast<REAL>(size_), 0.1);
        }
        else {
            // Fallback: create path on the fly
            CornerShape cornerShape(CornerType::BottomRight, 0.1);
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

    void CornerThumb::SetHovered(bool hovered) {
        hovered_ = hovered;
    }

    void CornerThumb::SetBounds(int x, int y, int size) {
        x_ = x;
        y_ = y;
        size_ = size;
    }

} // namespace OroCpp
